/* cf-test
purpose = "Pack generated bit-fields according to their declared widths"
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
      ^^S, {data_member_spec(^^unsigned, {.name = "a", .bit_width = 3}),
            data_member_spec(^^unsigned, {.name = "b", .bit_width = 6})});
}
static_assert(offset_of(^^S::b).bits == 3);
int main() {
  S v{1, 41};
  return v.a + v.b;
}
