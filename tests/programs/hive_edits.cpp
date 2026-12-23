#include <cstdio>
#include <hive>

namespace {
using H = std::hive<int>;
using I = H::iterator;
constexpr int count = 256;
unsigned state = 5050;
int pick(int n) {
  state = state * 1664525u + 1013904223u;
  return int((state >> 8) % unsigned(n));
}

// The container chooses insertion positions. The model tracks membership
// and object identity independently, then checks both traversal directions.
struct Entry {
  int owner = -1;
  int *address = nullptr;
  I pos;
};
struct Model {
  Entry entries[count];
  int live[2]{};
  void transfer(int from, int to) {
    for (auto &e : entries)
      if (e.owner == from)
        e.owner = to;
    live[to] += live[from];
    live[from] = 0;
  }
  bool check(const H &h, int owner) const {
    if (h.size() != unsigned(live[owner]) || h.size() > h.capacity())
      return false;
    bool seen[count]{};
    int values[count];
    int n = 0;
    auto previous = h.end();
    for (auto p = h.begin(); p != h.end(); ++p) {
      int v = *p;
      if (v < 0 || v >= count || seen[v])
        return false;
      auto &e = entries[v];
      if (e.owner != owner || p != e.pos || &*p != e.address || !(p < h.end()))
        return false;
      if (n && !(previous < p))
        return false;
      previous = p;
      values[n++] = v;
      seen[v] = true;
    }
    if (n != live[owner])
      return false;
    for (auto v = h.rbegin(); v != h.rend(); ++v)
      if (!n || *v != values[--n])
        return false;
    return n == 0;
  }
};
int exercise(std::hive_limits limits) {
  H a(limits), b(limits);
  Model m;
  for (int step = 0; step < 8192; ++step) {
    int i = pick(count);
    Entry &e = m.entries[i];
    int op = pick(32);
    int j = pick(2);
    auto &h = j ? b : a;
    auto &other = j ? a : b;
    if (op == 0) {
      h.splice(other);
      m.transfer(1 - j, j);
    } else if (op == 1) {
      swap(a, b);
      for (auto &x : m.entries)
        if (x.owner >= 0)
          x.owner = 1 - x.owner;
      std::swap(m.live[0], m.live[1]);
    } else if (op == 2) {
      auto end = h.end();
      h.reserve(pick(count + 16));
      h.trim_capacity(pick(count + 16));
      if (h.end() != end)
        return 1;
    } else if (op == 3) {
      H temporary(std::move(h));
      if (!h.empty() || !m.check(temporary, j))
        return 2;
      h = std::move(temporary);
    } else if (e.owner == -1) {
      e.pos = h.emplace_hint(h.begin(), i);
      e.address = &*e.pos;
      e.owner = j;
      ++m.live[j];
    } else {
      auto &c = e.owner ? b : a;
      if (*e.address != i || c.get_iterator(e.address) != e.pos)
        return 3;
      auto next = e.pos;
      bool last = ++next == c.end();
      auto p = c.erase(e.pos);
      if (last ? p != c.end() : p != next)
        return 4;
      --m.live[e.owner];
      e.owner = -1;
    }
    if (step % 37 == 0 && (!m.check(a, 0) || !m.check(b, 1)))
      return 5;
  }
  return m.check(a, 0) && m.check(b, 1) ? 0 : 6;
}

int sparse() {
  H h(std::hive_limits(4096, 4096));
  for (int i = 0; i < 8192; ++i)
    h.emplace(i);
  auto first = h.begin();
  auto last = std::prev(h.end());
  int *address = &*last;
  h.erase(++h.begin(), last);
  if (h.size() != 2 || std::next(first) != last || std::prev(last) != first)
    return 1;
  for (int i = 1; i < 8191; ++i)
    h.emplace(i);
  if (address != &*last || *last != 8191 || *first != 0 || h.capacity() != 8192)
    return 2;
  h.sort();
  int n = 0;
  for (int x : h)
    if (x != n++)
      return 3;
  return n == 8192 ? 0 : 4;
}
} // namespace
int main() {
  if (auto rc = exercise({1, 1}))
    return rc;
  if (auto rc = exercise({2, 7}))
    return rc + 10;
  if (auto rc = exercise({63, 65}))
    return rc + 20;
  if (auto rc = exercise({65, 129}))
    return rc + 30;
  if (auto rc = sparse())
    return rc + 40;
  std::puts("32768 hive edits and 8192 sparse slots");
}
