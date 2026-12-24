/* cf-test
purpose = "Reflect a function type with a trailing return type"
clauses = ["meta.reflection.queries", "dcl.fct", "basic.scope.param"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
int f(int x) noexcept { return x; }
static_assert(type_of(^^f) == ^^auto(int) noexcept -> int);
using Fn = auto(int n) noexcept(sizeof(n) == 4) -> decltype(n);
static_assert(^^Fn != ^^auto(int) noexcept -> int);
static_assert(dealias(^^Fn) == type_of(^^f));
int main() { return 42; }
