/* cf-test
purpose = "Check nonmovable scope and move-only association requirements"
clauses = ["exec.scope.concepts", "exec.scope.simple.counting"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using Scope = simple_counting_scope;
using T = Scope::token;
static_assert(scope_token<T>);
static_assert(scope_association<decltype(std::declval<T>().try_associate())>);
static_assert(!std::movable<Scope> && Scope::max_associations > 0);
int main() { return 42; }
