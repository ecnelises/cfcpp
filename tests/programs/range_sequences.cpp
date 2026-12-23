#include <algorithm>
#include <cstdio>

// Compare every ternary word through length six with every ternary
// pattern through length three. Encode equal symbols at distinct positions.
int populate(int *out, int n, int word) {
  int counts[3] = {};
  for (int i = 0; i < n; ++i) {
    out[i] = word % 3;
    ++counts[out[i]];
    word /= 3;
  }
  return counts[0] * 100 + counts[1] * 10 + counts[2];
}

bool match(int *a, int *b, int start, int count) {
  for (int i = 0; i < count; ++i)
    if (a[start + i] != b[i])
      return false;
  return true;
}

bool compare_sequences(int *a, int n, int code, int *b, int m, int other) {
  int first = n, last = n;
  bool found = false;
  for (int k = 0; k + m <= n; ++k) {
    if (match(a, b, k, m)) {
      if (!found)
        first = k;
      last = k;
      found = true;
    }
  }
  auto r = std::ranges::search(a, a + n, b, b + m);
  auto s = std::ranges::find_end(a, a + n, b, b + m);
  if (r.begin() != a + first || r.end() != a + first + (found ? m : 0))
    return false;
  if (s.begin() != a + last || s.end() != a + last + (found ? m : 0))
    return false;
  if (std::ranges::contains_subrange(a, a + n, b, b + m) != found)
    return false;
  if (std::ranges::starts_with(a, a + n, b, b + m) != (found && first == 0))
    return false;
  if (std::ranges::ends_with(a, a + n, b, b + m) != (found && last + m == n))
    return false;
  if (std::ranges::equal(a, a + n, b, b + m) != (found && n == m))
    return false;
  if (std::ranges::is_permutation(a, a + n, b, b + m) != (code == other))
    return false;
  int common = 0;
  while (common < n && common < m && a[common] == b[common])
    ++common;
  auto mis = std::ranges::mismatch(a, a + n, b, b + m);
  return mis.in1 == a + common && mis.in2 == b + common;
}

bool check_order(int *a, int n, int code) {
  int ordered[6] = {};
  int k = 0;
  for (int x = 0; x < 3; ++x)
    for (int i = 0; i < n; ++i)
      if (a[i] == x)
        ordered[k++] = x;
  for (int middle = 0; middle <= n; ++middle) {
    int tmp[6] = {};
    for (int i = 0; i < n; ++i)
      tmp[i] = a[i];
    auto end = std::ranges::partial_sort(tmp, tmp + middle, tmp + n);
    if (end != tmp + n || !match(tmp, ordered, 0, middle))
      return false;
    int check = 0;
    for (int i = 0; i < n; ++i)
      check += tmp[i] == 0 ? 100 : (tmp[i] == 1 ? 10 : 1);
    if (check != code)
      return false;
  }
  std::ranges::make_heap(a, a + n);
  if (!std::ranges::is_heap(a, a + n))
    return false;
  std::ranges::sort_heap(a, a + n);
  return match(a, ordered, 0, n);
}

int main() {
  int a[6] = {}, b[3] = {};
  int total = 0;
  int words = 1;
  for (int n = 0; n <= 6; ++n) {
    for (int x = 0; x < words; ++x) {
      int code = populate(a, n, x);
      int patterns = 1;
      for (int m = 0; m <= 3; ++m) {
        for (int y = 0; y < patterns; ++y) {
          int other = populate(b, m, y);
          if (!compare_sequences(a, n, code, b, m, other)) {
            std::printf("sequence mismatch: %d %d %d %d\n", n, x, m, y);
            return 1;
          }
          ++total;
        }
        patterns *= 3;
      }
      if (!check_order(a, n, code)) {
        std::printf("order mismatch: %d %d\n", n, x);
        return 2;
      }
    }
    words *= 3;
  }
  std::printf("%d pairs\n", total);
}
