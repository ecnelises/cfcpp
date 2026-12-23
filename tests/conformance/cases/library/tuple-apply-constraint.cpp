/* cf-test
purpose = "An invalid application is rejected within a dependent requirement"
clauses = ["tuple.apply","meta.rel"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <tuple>
template <class F, class P>
concept CanApply = requires(F f, P p) { std::apply(f, p); };
static_assert(!CanApply<int, std::tuple<int>> && !CanApply<int, int>);
int main() { return 42; }
