/* cf-test
purpose = "Infer the type of a braced initial accumulator."
clauses = ["alg.fold"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_ranges_fold = 202207}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <optional>
struct X {
  int n;
};
int main() {
  X a[] = {{40}, {2}};
  auto x =
      std::ranges::fold_left(a, {0}, [](X l, X r) { return X{l.n + r.n}; });
  return x.n;
}
