/* cf-test
purpose = "Define a specialization of a declared class template"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct Box;
consteval {
  define_aggregate(^^Box<int>, {data_member_spec(^^int, {.name = "value"})});
}
int main() {
  Box<int> b{42};
  return b.value;
}
