/* cf-test
purpose = "Override a template definition for one specialization"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct X {
  bool normal;
};
consteval {
  define_aggregate(^^X<int>, {data_member_spec(^^int, {.name = "n"})});
}
int main() {
  X<int> s{41};
  X<char> t{true};
  return s.n + t.normal;
}
