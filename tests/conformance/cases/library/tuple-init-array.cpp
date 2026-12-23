/* cf-test
purpose = "Bind references directly to elements of an lvalue array."
clauses = ["tuple.cnstr"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <tuple>
#include <utility>
#include <compare>
#include <concepts>
#include <array>
int main() {
  std::array a{40, 2};
  std::tuple<int &, int &> p(a);
  std::get<0>(p) += 1;
  std::get<1>(p) -= 1;
  return a[0] + a[1];
}
