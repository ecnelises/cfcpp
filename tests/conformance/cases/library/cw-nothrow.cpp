/* cf-test
purpose = "Invocation is nonthrowing when the result has been computed in a constant expression"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
constexpr int f(int i) { return i; }
static_assert(noexcept(std::cw<f>(std::cw<42>)));
static_assert(!noexcept(std::cw<f>(42)));
int main() { return 42; }
