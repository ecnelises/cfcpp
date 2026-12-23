/* cf-test
purpose = "Select the non-throwing overload for a named generator in C++26."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <generator>
#include <ranges>
#include <utility>
using P = std::generator<int>::promise_type;
using E = std::ranges::elements_of<std::generator<int> &>;
static_assert(noexcept(std::declval<P &>().yield_value(std::declval<E>())));
int main() { return 42; }
