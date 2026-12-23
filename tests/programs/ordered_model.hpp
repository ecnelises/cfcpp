#pragma once
#include <iterator>

namespace ordered_model {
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

} // namespace ordered_model
