#include <algorithm>
#include <cstdio>
#include <forward_list>
#include <list>
#include <utility>

namespace {
unsigned seed = 4950;
int sample(int n) {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return static_cast<int>(seed % static_cast<unsigned>(n));
}

struct Record {
  int key, serial;
  static inline int live;
  Record(int k, int s) : key(k), serial(s) { ++live; }
  Record(const Record &) = delete;
  Record &operator=(const Record &) = delete;
  ~Record() { --live; }
};
struct Less {
  bool operator()(const Record &a, const Record &b) const {
    return a.key < b.key;
  }
};
struct Same {
  bool operator()(const Record &a, const Record &b) const {
    return a.key == b.key;
  }
};

// Keep an independent flat sequence of keys and insertion identities.
// No operation below may copy or move the Record objects themselves.
template <class C, bool Both> struct Sequence {
  using Iterator = typename C::iterator;
  struct Entry {
    int key, serial;
    Record *address;
    Iterator saved;
  };
  C chain;
  Entry model[96]{};
  int size = 0;

  Iterator position(int index) {
    auto it = chain.begin();
    for (int i = 0; i < index; ++i)
      ++it;
    return it;
  }
  Iterator before(int index) {
    auto it = chain.before_begin();
    for (int i = 0; i < index; ++i)
      ++it;
    return it;
  }
  bool valid() {
    if (chain.empty() != (size == 0))
      return false;
    auto it = chain.begin();
    for (int i = 0; i < size; ++i, ++it) {
      const auto &e = model[i];
      if (it == chain.end() || &*it != e.address || it != e.saved ||
          it->key != e.key || it->serial != e.serial)
        return false;
    }
    if (it != chain.end())
      return false;
    if constexpr (Both) {
      if (chain.size() != static_cast<std::size_t>(size))
        return false;
      for (int i = size; i > 0; --i)
        if (&*--it != model[i - 1].address)
          return false;
      if (it != chain.begin())
        return false;
    }
    return true;
  }
  void put(int at, Entry e) {
    for (int i = size; i > at; --i)
      model[i] = model[i - 1];
    model[at] = e;
    ++size;
  }
  void drop(int at, int n) {
    size -= n;
    for (int i = at; i < size; ++i)
      model[i] = model[i + n];
  }
  void add(int at, int key, int serial) {
    Iterator i;
    if constexpr (Both)
      i = chain.emplace(position(at), key, serial);
    else
      i = chain.emplace_after(before(at), key, serial);
    put(at, {key, serial, &*i, i});
  }
  bool erase(int left, int right) {
    auto end = position(right);
    Iterator result;
    if constexpr (Both)
      result = chain.erase(position(left), end);
    else
      result = chain.erase_after(before(left), end);
    drop(left, right - left);
    return result == end;
  }
  void transfer(int at, Sequence &src, int left, int right) {
    if constexpr (Both)
      chain.splice(position(at), src.chain, src.position(left),
                   src.position(right));
    else
      chain.splice_after(before(at), src.chain, src.before(left),
                         src.position(right));
    Entry saved[96];
    for (int i = left; i < right; ++i)
      saved[i - left] = src.model[i];
    src.drop(left, right - left);
    if (this == &src && at > right)
      at -= right - left;
    for (int i = left; i < right; ++i)
      put(at + i - left, saved[i - left]);
  }
  void reverse() {
    chain.reverse();
    for (int i = 0; i < size / 2; ++i)
      std::swap(model[i], model[size - i - 1]);
  }
  void sort() {
    chain.sort(Less{});
    for (int i = 1; i < size; ++i) {
      auto e = model[i];
      int j = i;
      while (j > 0 && e.key < model[j - 1].key) {
        model[j] = model[j - 1];
        --j;
      }
      model[j] = e;
    }
  }
  void merge(Sequence &other) {
    sort();
    other.sort();
    chain.merge(other.chain, Less{});
    int j = 0;
    for (int i = 0; i < other.size; ++i) {
      auto e = other.model[i];
      while (j < size && model[j].key <= e.key)
        ++j;
      put(j++, e);
    }
    other.size = 0;
  }
  bool unique() {
    int kept = 0;
    for (int i = 0; i < size; ++i)
      if (!kept || model[kept - 1].key != model[i].key)
        model[kept++] = model[i];
    auto removed = chain.unique(Same{});
    int old = size;
    size = kept;
    return removed == static_cast<std::size_t>(old - kept);
  }
  void exchange(Sequence &other) {
    chain.swap(other.chain);
    int n = std::min(size, other.size);
    for (int i = 0; i < n; ++i)
      std::swap(model[i], other.model[i]);
    for (int i = n; i < size; ++i)
      other.model[i] = model[i];
    for (int i = n; i < other.size; ++i)
      model[i] = other.model[i];
    std::swap(size, other.size);
  }
  bool step(int serial, Sequence &other) {
    int choice = sample(16);
    int at = sample(size + 1);
    if ((choice < 6 || !size) && size + other.size < 96)
      add(at, sample(12), serial);
    else if (choice < 7 && size) {
      int left = sample(size);
      int count = 1 + sample(std::min(6, size - left));
      if (!erase(left, left + count))
        return false;
    } else if (choice == 7)
      reverse();
    else if (choice == 8)
      sort();
    else if (choice == 9) {
      if (!unique())
        return false;
    } else if (choice == 10)
      merge(other);
    else if (choice == 11)
      exchange(other);
    else if (choice == 12 && size > 1) {
      int left = sample(size), right = left + 1 + sample(size - left);
      if (left)
        transfer(0, *this, left, right);
      else if (right < size)
        transfer(size, *this, left, right);
    } else {
      int left = sample(other.size + 1);
      int right = left + sample(other.size - left + 1);
      transfer(at, other, left, right);
    }
    return valid() && other.valid() && Record::live == size + other.size;
  }
};
template <class C, bool Both> bool run() {
  Sequence<C, Both> a, b;
  for (int i = 0; i < 8192; ++i)
    if (!(sample(2) ? a.step(i, b) : b.step(i, a))) {
      std::printf("failed at edit %d with seed %u\n", i, seed);
      return false;
    }
  return true;
}
} // namespace
int main() {
  if (!run<std::list<Record>, true>() || Record::live)
    return 1;
  if (!run<std::forward_list<Record>, false>() || Record::live)
    return 2;
  std::puts("16384 linked sequence edits");
}
