/* cf-test
purpose = "An alias template whose default refers to a generated type survives an ordinary splice."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries", "meta.reflection.define.aggregate"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Item;
consteval {
  define_aggregate(^^Item, {data_member_spec(^^int, {.name = "value"})});
}
template<class T> struct Box { T item; };
template<class T, class U = Box<T>> using Packet = U;
constexpr auto p = substitute(^^Packet, {^^Item});
static_assert(p == ^^Packet<Item>);
static_assert(template_arguments_of(p)[1] == ^^Box<Item>);
int main() { typename [:p:] x{Item{42}}; return x.item.value; }
