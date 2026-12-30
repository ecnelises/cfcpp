/* cf-test
purpose = "Return a counted iterator with no remaining elements."
clauses = ["sort", "counted.iterator"]
mode = "run"
result = 42
*/
#include <algorithm>
#include <iterator>
int main() {
  int a[44] = {};
  for (int i = 0; i < 43; ++i)
    a[i] = i * 31 % 43;
  auto it = std::ranges::sort(std::counted_iterator<int *>(a, 43),
                              std::default_sentinel);
  if (it.count() != 0 || it.base() != a + 43 || a[43] != 0)
    return 1;
  for (int i = 0; i < 43; ++i)
    if (a[i] != i)
      return 2;
  return 42;
}
