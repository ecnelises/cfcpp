/* cf-test
purpose = "Make an injected class complete only after the enclosing constant evaluation succeeds"
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Item;
template<info R> consteval void fill() {
  define_aggregate(R, {data_member_spec(^^int, {.name = "value"})});
  if (is_complete_type(R))
    throw 0;
}
consteval {
  fill<^^Item>();
  if (is_complete_type(^^Item))
    throw 1;
}
static_assert(is_complete_type(^^Item));
int main() { return Item{42}.value; }
