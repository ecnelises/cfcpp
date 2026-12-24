/* cf-test
purpose = "An already complete class cannot be redefined"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {};
consteval { // cf-fail
  define_aggregate(^^S, {});
}
int main() { return 42; }
