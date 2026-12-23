#include "ordered_model.hpp"
#include <cstdio>
#include <flat_map>
#include <flat_set>

namespace {
using namespace ordered_model;

template <bool Map, bool Multi, class C> int exercise() {
  C c;
  Sequence a;
  for (int step = 0; step < 8192; ++step) {
    int k = sample(81) - 40, lo = a.lower(k), hi = a.upper(k);
    int op = a.size > 248 ? 6 : sample(13);
    if (op <= 2) {
      // Every hint in the equivalent range is a distinct possible gap.
      int hint = sample(a.size + 1);
      auto pos = c.begin() + hint;
      auto result = [&]() {
        if constexpr (Map)
          return c.emplace_hint(pos, k, step);
        else
          return c.emplace_hint(pos, k);
      }();
      int gap = lo;
      if constexpr (Multi)
        gap = hint < lo ? lo : hint > hi ? hi : hint;
      if (Multi || lo == hi)
        a.insert(gap, {k, step});
      if (result != c.begin() + gap || !matches<Map>(*result, a.values[gap]))
        return 1;
    } else if (op < 6) {
      // Interleave new and old keys. Each new group carries distinct
      // values, including equal keys in the same incoming range.
      typename C::value_type batch[8];
      int n = 1 + sample(8);
      bool sorted = op == 5;
      for (int i = 0; i < n; ++i) {
        int key = sorted ? k + 2 * i : sample(81) - 40;
        int value = 10000 + step * 8 + i;
        int first = a.lower(key), last = a.upper(key);
        if (Multi || first == last)
          a.insert(last, {key, value});
        if constexpr (Map)
          batch[i] = {key, value};
        else
          batch[i] = key;
      }
      if (sorted) {
        if constexpr (Multi)
          c.insert(std::sorted_equivalent, batch, batch + n);
        else
          c.insert(std::sorted_unique, batch, batch + n);
      } else
        c.insert(batch, batch + n);
    } else if (op == 6 && a.size) {
      int i = sample(a.size), j = i + 1 + sample(a.size - i);
      auto result = c.erase(c.cbegin() + i, c.cbegin() + j);
      a.erase(i, j);
      if (result != c.begin() + i)
        return 2;
    } else if (op == 7) {
      if (c.erase(k) != unsigned(hi - lo))
        return 3;
      a.erase(lo, hi);
    } else if (op == 8) {
      int old = a.size;
      for (int i = a.size - 1; i >= 0; --i)
        if ((a.values[i].key - k) % 7 == 0)
          a.erase(i, i + 1);
      auto removed = std::erase_if(c, [&](auto v) {
        if constexpr (Map)
          return (v.first - k) % 7 == 0;
        else
          return (v - k) % 7 == 0;
      });
      if (removed != unsigned(old - a.size))
        return 4;
    } else if (op == 9 && a.size) {
      auto data = std::move(c).extract();
      if (!c.empty())
        return 5;
      if constexpr (Map) {
        int i = sample(a.size);
        if (data.keys[i] != a.values[i].key ||
            data.values[i] != a.values[i].payload)
          return 6;
        data.values[i] = step;
        a.values[i].payload = step;
        c.replace(std::move(data.keys), std::move(data.values));
      } else
        c.replace(std::move(data));
    } else if (op == 10 && a.size) {
      auto copy = c;
      if (copy != c || !(copy <=> c == 0))
        return 7;
      c.clear();
      swap(c, copy);
      if (!copy.empty())
        return 8;
    } else if (op == 11 && a.size) {
      int i = sample(a.size);
      auto next = c.erase(c.begin() + i);
      a.erase(i, i + 1);
      if (next != c.begin() + i)
        return 9;
    } else {
      if constexpr (Map && !Multi) {
        auto p = c.insert_or_assign(c.cbegin() + sample(a.size + 1), k, step);
        if (p != c.begin() + lo)
          return 10;
        if (lo == hi)
          a.insert(lo, {k, step});
        else
          a.values[lo].payload = step;
      } else {
        if constexpr (Map)
          c.emplace(k, step);
        else
          c.emplace(k);
        if (Multi || lo == hi)
          a.insert(hi, {k, step});
      }
    }
    if (!verify<Map>(c, a, k))
      return 11;
    if constexpr (Map)
      if (c.keys().size() != c.values().size())
        return 12;
  }
  return 0;
}

struct Counter {
  int *calls;
  bool operator()(int a, int b) const {
    ++*calls;
    return a < b;
  }
};
int complexity() {
  int calls = 0;
  std::flat_set<int, Counter> s(Counter{&calls});
  int odds[2048];
  for (int i = 0; i < 2048; ++i) {
    s.emplace_hint(s.end(), 2 * i);
    odds[i] = 2 * i + 1;
  }
  if (calls > 4096)
    return 1;
  calls = 0;
  s.insert(std::sorted_unique, odds, odds + 2048);
  if (calls > 8192 || s.size() != 4096)
    return 2;
  calls = 0;
  for (int i = 0; i < 4096; ++i)
    if (s.find(i) != s.begin() + i)
      return 3;
  return calls <= 14 * 4096 ? 0 : 4;
}
} // namespace
int main() {
  if (auto rc = exercise<false, false, std::flat_set<int>>())
    return rc;
  if (auto rc = exercise<false, true, std::flat_multiset<int>>())
    return rc + 20;
  if (auto rc = exercise<true, false, std::flat_map<int, int>>())
    return rc + 40;
  if (auto rc = exercise<true, true, std::flat_multimap<int, int>>())
    return rc + 60;
  if (auto rc = complexity())
    return rc + 80;
  std::puts("32768 flat container edits and 4096 searches");
}
