/* cf-test
purpose = "Reject a void invocation result during overload participation."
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
struct Bad {
  void operator()(int, int) const;
};
template <class F>
concept CanFold =
    requires(int (&r)[2], F f) { std::ranges::fold_left(r, 0, f); };
static_assert(!CanFold<Bad>);
static_assert(CanFold<std::plus<>>);
int main() { return 42; }
