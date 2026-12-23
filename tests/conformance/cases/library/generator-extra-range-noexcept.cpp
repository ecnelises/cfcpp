/* cf-test
purpose = "Check the edition-dependent exception specification of generic delegation."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <ranges>
#include <utility>
using P = std::generator<int &>::promise_type;
using E = std::ranges::elements_of<int (&)[2]>;
#if __cplusplus >= 202603L
static_assert(!noexcept(std::declval<P &>().yield_value(std::declval<E>())));
#else
static_assert(noexcept(std::declval<P &>().yield_value(std::declval<E>())));
#endif
int main() { return 42; }
