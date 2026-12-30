/* cf-test
purpose = "Return the end of a permuted subrange after sorting."
clauses = ["sort"]
mode = "run"
result = 42
*/
#include <algorithm>
int main() {
  constexpr int n = 129;
  int v[n + 2] = {}, counts[n] = {};
  v[0] = -5;
  v[n + 1] = n + 1;
  for (int i = 0; i < n; ++i) {
    int k = (i * 79) % n;
    ++counts[k];
    v[i + 1] = k;
  }
  if (std::ranges::sort(v + 1, v + n + 1) != v + n + 1)
    return 3;
  if (v[0] != -5 || v[n + 1] != n + 1)
    return 1;
  for (int i = 1; i <= n; ++i) {
    int k = v[i];
    if (k < 0 || k >= n || --counts[k] < 0 || v[i - 1] > k)
      return 2;
  }
  return 42;
}
