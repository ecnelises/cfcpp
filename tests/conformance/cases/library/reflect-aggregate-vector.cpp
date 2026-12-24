/* cf-test
purpose = "Build an aggregate from a dynamic sequence of descriptions"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X;
consteval {
  std::vector<info> members;
  members.push_back(data_member_spec(^^int, {.name = "a"}));
  members.push_back(data_member_spec(^^int, {.name = "b"}));
  define_aggregate(^^X, members);
}
int main() {
  X v{20, 22};
  return v.a + v.b;
}
