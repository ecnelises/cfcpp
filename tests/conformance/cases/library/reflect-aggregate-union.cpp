/* cf-test
purpose = "Define and initialize a union at compile time"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
union U;
consteval {
  define_aggregate(^^U, {data_member_spec(^^int, {.name = "i"}),
                         data_member_spec(^^long long, {.name = "l"})});
}
static_assert(sizeof(U) == 8);
int main() {
  U u{42};
  return u.i;
}
