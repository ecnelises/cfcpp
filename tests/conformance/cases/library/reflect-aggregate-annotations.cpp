/* cf-test
purpose = "Attach constant annotations to an injected member"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval {
  define_aggregate(
      ^^S, {data_member_spec(
               ^^int, {.name = "n", .annotations = {reflect_constant(42)}})});
}
int main() { return extract<int>(annotations_of(^^S::n)[0]); }
