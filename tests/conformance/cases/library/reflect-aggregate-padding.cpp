/* cf-test
purpose = "Keep unnamed zero-width bit-fields out of aggregate initialization"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X;
consteval {
  define_aggregate(^^X, {data_member_spec(^^int, {.name = "a"}),
                         data_member_spec(^^unsigned, {.bit_width = 0}),
                         data_member_spec(^^int, {.name = "b"})});
}
int main() {
  X v{40, 2};
  return v.a + v.b;
}
