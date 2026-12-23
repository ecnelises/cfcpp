/* cf-test
purpose = "Distinguish left and right association with ordered concatenation."
clauses = ["alg.fold"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_fold = 202207}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <optional>
#include <string>
int main() {
  int a[] = {1, 2, 3};
  auto l = std::ranges::fold_left(a, std::string(""), [](std::string s, int n) {
    s += char('0' + n);
    return s;
  });
  auto r =
      std::ranges::fold_right(a, std::string(""), [](int n, std::string s) {
        s += char('0' + n);
        return s;
      });
  return l == "123" && r == "321" ? 42 : 1;
}
