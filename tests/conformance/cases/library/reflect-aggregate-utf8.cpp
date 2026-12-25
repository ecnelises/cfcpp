/* cf-test
purpose = "Accept a UTF-8 member identifier"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval {
  auto i = define_aggregate(^^S, {data_member_spec(^^int, {.name = u8"值"})});
  if (i != ^^S)
    throw 1;
}
int main() {
  S s{42};
  return s.值;
}
