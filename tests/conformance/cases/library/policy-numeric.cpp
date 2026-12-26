/* cf-test
purpose = "Check execution policy overloads for reductions, prefix sums, transformed scans and adjacent differences."
clauses = ["algorithms.parallel.overloads", "numeric.ops", "adjacent.difference"]
mode = "run"
result = 42
*/
#include <execution>
#include <numeric>
int main() {
  const auto p = std::execution::par;
  int a[]{1, 2, 3};
  int b[]{2, 4, 6};
  int out[3]{};
  auto twice = [](int x) { return 2 * x; };
  auto add = [](int x, int y) { return x + y; };
  if (std::reduce(p, a, a + 3) != 6 || std::reduce(p, a, a, 7) != 7)
    return 1;
  if (std::transform_reduce(p, a, a + 3, b, 0) != 28)
    return 2;
  if (std::exclusive_scan(p, a, a + 3, out, 4) != out + 3 || out[2] != 7)
    return 3;
  std::inclusive_scan(std::execution::seq, a, a + 3, out);
  if (out[0] != 1 || out[2] != 6)
    return 4;
  std::transform_inclusive_scan(p, a, a + 3, out, add, twice, 1);
  if (out[1] != 7 || out[2] != 13)
    return 5;
  std::transform_exclusive_scan(p, a, a + 3, out, 1, add, twice);
  if (out[0] != 1 || out[2] != 7)
    return 6;
  std::adjacent_difference(std::execution::unseq, out, out + 3, b);
  if (b[0] != 1 || b[1] != 2 || b[2] != 4)
    return 7;
  auto diff = [](int &current, int &previous) { return current - previous; };
  if (std::adjacent_difference(p, a, a, b, diff) != b ||
      std::adjacent_difference(p, a, a + 3, b, diff) != b + 3 || b[0] != 1 ||
      b[1] != 1 || b[2] != 1)
    return 8;
  return std::transform_reduce(p, a, a + 3, 30, add, twice);
}
