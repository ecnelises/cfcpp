/* cf-test
purpose = "Include exceptional completion for a potentially throwing continuation"
clauses = ["exec.then", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <exception>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(just(40) | then([](int n) { return n + 2; }));
static_assert(
    std::same_as<completion_signatures_of_t<S>,
                 completion_signatures<set_value_t(int),
                                       set_error_t(std::exception_ptr)>>);
int main() { return 42; }
