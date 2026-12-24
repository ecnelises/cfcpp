/* cf-test
purpose = "An injected declaration requires a member description"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval { // cf-fail
  define_aggregate(^^S, {^^int});
}
int main() { return 42; }
