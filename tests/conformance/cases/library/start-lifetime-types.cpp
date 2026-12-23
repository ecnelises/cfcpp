/* cf-test
purpose = "Check arrays, references, member pointers and function types independently."
clauses = ["meta.unary.prop","basic.types.general"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_is_implicit_lifetime = 202302}
*/
#include <memory>
#include <new>
#include <type_traits>
enum E { a };
struct X;
using F = int(int);
static_assert(std::is_implicit_lifetime<E>::value);
static_assert(std::is_implicit_lifetime_v<int X::*>);
static_assert(std::is_implicit_lifetime_v<const volatile int *>);
static_assert(std::is_implicit_lifetime_v<decltype(nullptr)>);
static_assert(std::is_implicit_lifetime_v<int[]>);
static_assert(!std::is_implicit_lifetime_v<int &>);
static_assert(!std::is_implicit_lifetime_v<int &&>);
static_assert(!std::is_implicit_lifetime_v<void>);
static_assert(!std::is_implicit_lifetime_v<F>);
int main() { return 42; }
