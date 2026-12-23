#include <cstdio>
#include <deque>
#include <utility>

// Deliberately independent of the block map. Every middle edit on the
// reference side shifts the suffix of one plain, fixed-size array.
namespace {
unsigned seed = 5050;
unsigned draw(unsigned limit) {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed % limit;
}
struct Model {
  int data[1024]{};
  int count = 0;
  void insert(int pos, int n, int value) {
    for (int i = count; i > pos; --i)
      data[i - 1 + n] = data[i - 1];
    for (int i = 0; i < n; ++i)
      data[pos + i] = value;
    count += n;
  }
  void erase(int pos, int n) {
    for (int i = pos; i + n < count; ++i)
      data[i] = data[i + n];
    count -= n;
  }
};
using D = std::deque<int>;
bool compare(const D &d, const Model &m, bool all) {
  if (d.size() != static_cast<std::size_t>(m.count) ||
      d.end() - d.begin() != m.count || d.empty() != (m.count == 0))
    return false;
  if (!m.count)
    return true;
  if (d.front() != m.data[0] || d.back() != m.data[m.count - 1])
    return false;
  int k = draw(m.count);
  if (d[k] != m.data[k] || d.at(k) != m.data[k] ||
      d.rbegin()[m.count - k - 1] != m.data[k])
    return false;
  if (all) {
    int i = 0;
    for (int v : d)
      if (v != m.data[i++])
        return false;
    if (i != m.count)
      return false;
    for (int j = 0; j < m.count; ++j)
      if (*(d.end() - (m.count - j)) != m.data[j])
        return false;
  }
  return true;
}
bool step(D &d, Model &m, int tick) {
  int v = draw(10000);
  int n = m.count;
  int op = draw(13);
  if (n < 32)
    op = draw(2);
  if (n > 880)
    op = 4;
  if (op == 0 || op == 1) {
    int k = n ? draw(n) : 0;
    int *saved = n ? &d[k] : nullptr;
    if (op == 0)
      d.push_front(v);
    else
      d.push_back(v);
    m.insert(op == 0 ? 0 : n, 1, v);
    if (n && saved != &d[k + (op == 0)])
      return false;
  } else if (op == 2 || op == 3) {
    auto middle = d.begin() + n / 2;
    if (op == 2)
      d.pop_front();
    else
      d.pop_back();
    m.erase(op == 2 ? 0 : n - 1, 1);
    if (middle != d.begin() + (n / 2 - (op == 2)))
      return false;
  } else if (op == 4) {
    int pos = draw(n);
    int len = draw(n - pos + 1);
    if (n <= 880 && len > 10)
      len = 10;
    auto after = d.erase(d.cbegin() + pos, d.cbegin() + pos + len);
    m.erase(pos, len);
    if (after != d.begin() + pos)
      return false;
  } else if (op == 5 || op == 6) {
    int pos = draw(n + 1);
    int len = draw(8);
    if (op == 5) {
      int from = draw(n);
      v = m.data[from];
      auto it = d.insert(d.begin() + pos, len, d[from]);
      if (it != d.begin() + pos)
        return false;
    } else {
      int a[8];
      for (int i = 0; i < len; ++i)
        a[i] = v;
      auto it = d.insert(d.cbegin() + pos, a, a + len);
      if (it != d.begin() + pos)
        return false;
    }
    m.insert(pos, len, v);
  } else if (op == 7) {
    int pos = draw(n + 1);
    auto it = d.emplace(d.cbegin() + pos, v);
    m.insert(pos, 1, v);
    if (*it != v || it != d.begin() + pos)
      return false;
  } else if (op == 8) {
    int pos = draw(n);
    auto it = d.erase(d.cbegin() + pos);
    m.erase(pos, 1);
    if (it != d.begin() + pos)
      return false;
  } else if (op == 9) {
    int len = draw(720);
    d.resize(len, v);
    if (len < n)
      m.erase(len, n - len);
    else
      m.insert(n, len - n, v);
  } else if (op == 10) {
    int pos = draw(n);
    d.at(pos) = v;
    m.data[pos] = v;
  } else if (op == 11) {
    D temp(d);
    auto it = d.begin() + n / 2;
    d.swap(temp);
    if (it != temp.begin() + n / 2 || *it != m.data[n / 2] || d != temp)
      return false;
    d = std::move(temp);
  } else
    d.shrink_to_fit();
  return compare(d, m, tick % 31 == 0);
}
} // namespace
int main() {
  Model m;
  D d;
  constexpr int count = 24576;
  for (int i = 0; i < count; ++i) {
    if (!step(d, m, i)) {
      std::printf("deque mismatch at %d (state %u)\n", i, seed);
      return 1;
    }
  }
  if (!compare(d, m, true))
    return 2;
  std::printf("%d deque edits\n", count);
}
