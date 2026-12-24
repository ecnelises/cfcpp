/* cf-test
purpose = "Check the cancellable counting scope and token concepts"
clauses = ["exec.scope.concepts", "exec.scope.counting"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using Scope = counting_scope;
using T = Scope::token;
static_assert(scope_token<T>);
static_assert(scope_association<decltype(std::declval<T>().try_associate())>);
static_assert(!std::movable<Scope> && Scope::max_associations > 0);
int main() { return 42; }
