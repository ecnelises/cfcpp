/* cf-test
purpose = "Copy, filter and transform into an output iterator that has no readable value type."
clauses = ["alg.copy", "alg.transform", "alg.reverse"]
hosted = true
mode = "run"
result = 42
*/
#include <algorithm>
#include <iterator>
#include <vector>
int main() {
  int a[] = {2, 5, 7};
  std::vector<int> data;
  auto out = std::back_inserter(data);
  out = std::copy(a, a + 1, out);
  out = std::copy_if(a, a + 3, out, [](int x) { return x > 4; });
  out = std::transform(a, a + 2, out, [](int n) { return n * 2; });
  out = std::transform(a, a + 1, a + 1, out, [](int n, int m) { return n + m; });
  std::reverse_copy(a + 2, a + 3, out);
  if (data.size() != 7 || data[0] != 2 || data[1] != 5 || data[2] != 7 ||
      data[3] != 4 || data[4] != 10 || data[5] != 7 || data[6] != 7)
    return 1;
  int total = 0;
  for (int value : data) total += value;
  return total;
}
