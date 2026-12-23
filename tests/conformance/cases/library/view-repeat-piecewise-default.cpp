/* cf-test
purpose = "Omitting the second tuple constructs the default bound"
clauses = ["range.repeat.view"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <tuple>
struct X {
  int n;
  explicit X(int a) : n(a) {}
};
int main() {
  std::ranges::repeat_view<X> r(std::piecewise_construct, std::make_tuple(42));
  return r[2].n;
}
