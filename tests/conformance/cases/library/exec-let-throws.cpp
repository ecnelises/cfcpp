/* cf-test
purpose = "Include errors when producing the inner sender can throw"
clauses = ["exec.let", "exec.cmplsig"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <exception>
#include <execution>

namespace ex = std::execution;
using namespace ex;
using S = decltype(just(41) | let_value([](int &i) { return just(i + 1); }));
static_assert(
    std::same_as<completion_signatures_of_t<S, env<>>,
                 completion_signatures<set_value_t(int),
                                       set_error_t(std::exception_ptr)>>);
int main() { return 42; }
