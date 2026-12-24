/* cf-test
purpose = "Define an empty class in a consteval block"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval { define_aggregate(^^S, {}); }
static_assert(sizeof(S) == 1);
int main() { return 42; }
