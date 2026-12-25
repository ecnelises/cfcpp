/* cf-test
purpose = "A one-factor product wraps its input elements in one-tuples."
clauses = ["range.cartesian.overview", "range.cartesian.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_cartesian_product = 202207 }
*/
#include <ranges>
int main() {
  int a[]{20, 22};
  int total = 0;
  for (auto [x] : std::views::cartesian_product(a))
    total += x;
  return total;
}
