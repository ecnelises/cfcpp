#include <cstdio>
#include <iterator>
#include <map>
#include <set>
#include <utility>

namespace {
unsigned state = 5050;
int sample(int n) {
  state ^= state << 13;
  state ^= state >> 17;
  state ^= state << 5;
  return int(state % unsigned(n));
}

// An independent sorted sequence. Distinct payloads make changes in the
// relative order of equivalent map entries observable.
struct Entry {
  int key, payload;
};
struct Sequence {
  Entry values[256];
  int size = 0;
  int lower(int key) const {
    int i = 0;
    while (i < size && values[i].key < key)
      ++i;
    return i;
  }
  int upper(int key) const {
    int i = 0;
    while (i < size && values[i].key <= key)
      ++i;
    return i;
  }
  void insert(int i, Entry x) {
    for (int j = size; j > i; --j)
      values[j] = values[j - 1];
    values[i] = x;
    ++size;
  }
  void erase(int first, int last) {
    for (int i = last; i < size; ++i)
      values[i - last + first] = values[i];
    size -= last - first;
  }
};
template <bool Map, class T> bool matches(const T &value, Entry x) {
  if constexpr (Map)
    return value.first == x.key && value.second == x.payload;
  else
    return value == x.key;
}

template <bool Map, class C>
bool verify(const C &c, const Sequence &a, int key) {
  if (c.size() != unsigned(a.size) || c.empty() != (a.size == 0))
    return false;
  auto forward = c.begin();
  auto reverse = c.rbegin();
  for (int i = 0; i < a.size; ++i) {
    if (forward == c.end() || !matches<Map>(*forward, a.values[i]) ||
        reverse == c.rend() ||
        !matches<Map>(*reverse, a.values[a.size - i - 1]))
      return false;
    ++forward;
    ++reverse;
  }
  if (forward != c.end() || reverse != c.rend())
    return false;
  int lo = a.lower(key), hi = a.upper(key);
  auto range = c.equal_range(key);
  return c.count(key) == unsigned(hi - lo) && c.contains(key) == (lo != hi) &&
         (c.find(key) != c.end()) == (lo != hi) &&
         range.first == c.lower_bound(key) &&
         range.second == c.upper_bound(key) &&
         std::distance(c.begin(), range.first) == lo &&
         std::distance(c.begin(), range.second) == hi;
}

template <bool Map, bool Multi, class C> int check() {
  C c;
  Sequence a;
  for (int step = 0; step < 8192; ++step) {
    int k = sample(63) - 31, lo = a.lower(k), hi = a.upper(k);
    int op = a.size == 256 ? 6 : sample(12);
    if (op < 5) {
      auto add = [&]() {
        if constexpr (Map)
          return c.emplace(k, step);
        else
          return c.emplace(k);
      };
      auto result = add();
      if constexpr (Multi) {
        a.insert(hi, {k, step});
        if (!matches<Map>(*result, a.values[hi]))
          return 1;
      } else {
        if (result.second != (lo == hi))
          return 2;
        if (lo == hi)
          a.insert(lo, {k, step});
        if (!matches<Map>(*result.first, a.values[lo]))
          return 3;
      }
    } else if (op == 5) {
      if (c.erase(k) != unsigned(hi - lo))
        return 4;
      a.erase(lo, hi);
    } else if (op == 6 && a.size) {
      int i = sample(a.size);
      auto next = c.erase(std::next(c.cbegin(), i));
      a.erase(i, i + 1);
      if (next != std::next(c.begin(), i))
        return 5;
    } else if (op == 7 && a.size) {
      int i = sample(a.size), j = i + sample(a.size - i + 1);
      auto next = c.erase(std::next(c.cbegin(), i), std::next(c.cbegin(), j));
      a.erase(i, j);
      if (next != std::next(c.begin(), i))
        return 6;
    } else if (op == 8 && a.size) {
      int i = sample(a.size);
      auto node = c.extract(std::next(c.cbegin(), i));
      if (node.empty())
        return 7;
      auto x = a.values[i];
      a.erase(i, i + 1);
      x.key = k;
      if constexpr (Map) {
        if (node.mapped() != x.payload)
          return 8;
        node.key() = k;
      } else
        node.value() = k;
      int pos = a.upper(k);
      if constexpr (Multi) {
        auto p = c.insert(std::move(node));
        a.insert(pos, x);
        if (!matches<Map>(*p, x))
          return 9;
      } else {
        auto r = c.insert(std::move(node));
        bool fresh = pos == a.lower(k);
        if (r.inserted != fresh || r.node.empty() != fresh)
          return 10;
        if (fresh)
          a.insert(pos, x);
      }
    } else if (op == 9) {
      auto hint = c.upper_bound(k);
      if constexpr (Map)
        c.emplace_hint(hint, k, step);
      else
        c.emplace_hint(hint, k);
      if (Multi || lo == hi)
        a.insert(hi, {k, step});
    } else if (op == 10) {
      if constexpr (Map && !Multi) {
        auto r = c.insert_or_assign(k, step);
        if (r.second != (lo == hi))
          return 11;
        if (lo == hi)
          a.insert(lo, {k, step});
        else
          a.values[lo].payload = step;
      } else if ((step & 15) == 0) {
        C copy(c);
        if (!verify<Map>(copy, a, k))
          return 12;
        c.swap(copy);
      }
    } else if (op == 11 && (step & 31) == 0) {
      c.clear();
      a.size = 0;
    }
    if (!verify<Map>(c, a, k))
      return 13;
  }
  return 0;
}
} // namespace
int main() {
  if (auto rc = check<false, false, std::set<int>>())
    return rc;
  if (auto rc = check<false, true, std::multiset<int>>())
    return rc + 20;
  if (auto rc = check<true, false, std::map<int, int>>())
    return rc + 40;
  if (auto rc = check<true, true, std::multimap<int, int>>())
    return rc + 60;
  std::puts("32768 ordered container edits");
}
