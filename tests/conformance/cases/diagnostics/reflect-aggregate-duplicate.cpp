/* cf-test
purpose = "Reject duplicate injected member names"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval { // cf-fail
  define_aggregate(^^S, {data_member_spec(^^int, {.name = "x"}),
                         data_member_spec(^^char, {.name = "x"})});
}
int main() { return 42; }
