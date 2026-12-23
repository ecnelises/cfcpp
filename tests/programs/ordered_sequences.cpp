#include "ordered_model.hpp"
#include <cstdio>
#include <map>
#include <set>
#include <utility>

namespace {
using namespace ordered_model;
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
