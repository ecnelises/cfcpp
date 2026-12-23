/* cf-test
purpose = "Check the exception specification for delegating an rvalue generator."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <ranges>
using P = std::generator<int>::promise_type;
using F = std::generator<int>;
static_assert(noexcept(std::declval<P &>().yield_value(
    std::declval<std::ranges::elements_of<F &&>>())));
int main() { return 42; }
