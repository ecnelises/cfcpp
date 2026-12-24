/* cf-test
purpose = "A dependent requirement cannot reflect its local parameter"
clauses = ["expr.reflect", "expr.prim.req"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>
concept CanReflect = requires(T x) { ^^x; };
static_assert(!CanReflect<int>);
int main() { return 42; }
