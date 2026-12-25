/* cf-test
purpose = "A rejected substitution cannot publish a generated class or poison a subsequent valid definition"
clauses = ["expr.const.core", "expr.const.reflect", "meta.reflection.define.aggregate", "expr.prim.req"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<bool> struct Tag {};
template<class T> concept Injectable = requires {
  typename Tag<(define_aggregate(^^T, {}), true)>;
};
struct Item;
static_assert(!Injectable<Item>);
static_assert(!is_complete_type(^^Item));
consteval {
  define_aggregate(^^Item, {data_member_spec(^^int, {.name = "n"})});
}
int main() { return Item{42}.n; }
