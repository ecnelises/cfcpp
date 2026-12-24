/* cf-test
purpose = "An injected member cannot have its enclosing class type"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval { // cf-fail
  define_aggregate(^^S, {data_member_spec(^^S, {.name = "x"})});
}
int main() { return 42; }
