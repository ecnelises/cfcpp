/* cf-test
purpose = "Initialize generated members by name"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval {
  define_aggregate(^^S, {data_member_spec(^^int, {.name = "x"}),
                         data_member_spec(^^int, {.name = "y"})});
}
int main() {
  S v{.x = 20, .y = 22};
  return v.x + v.y;
}
