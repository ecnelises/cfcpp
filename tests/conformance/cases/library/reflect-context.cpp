/* cf-test
purpose = "Distinguish current and unchecked access contexts"
clauses = ["meta.reflection.access.context"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto ac = access_context::current();
static_assert(ac.scope() == ^^::);
static_assert(access_context::unchecked().scope() == info{});
int main() { return 42; }
