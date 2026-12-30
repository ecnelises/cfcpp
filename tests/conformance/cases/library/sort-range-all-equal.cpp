/* cf-test
purpose = "Terminate on a range in which every comparison is false."
clauses = ["sort"]
mode = "run"
result = 42
*/
#include <algorithm>
int main() {
  constexpr int n = 133;
  int v[n + 2] = {}, counts[n] = {};
  v[0] = -5;
  v[n + 1] = n + 1;
  for (int i = 0; i < n; ++i) {
    int k = 23;
    ++counts[k];
    v[i + 1] = k;
  }
  std::sort(v + 1, v + n + 1);
  if (v[0] != -5 || v[n + 1] != n + 1)
    return 1;
  for (int i = 1; i <= n; ++i) {
    int k = v[i];
    if (k < 0 || k >= n || --counts[k] < 0 || v[i - 1] > k)
      return 2;
  }
  return 42;
}
