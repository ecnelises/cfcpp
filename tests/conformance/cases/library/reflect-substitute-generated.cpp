/* cf-test
purpose = "An injected record can be passed by identity to an ordinary class template through reflection."
clauses = ["meta.reflection.define.aggregate", "meta.reflection.substitute", "temp.inst"]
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
constexpr auto reflected = substitute(^^Box, {^^Item});
using Wrapped = [:reflected:];
static_assert(reflected == ^^Box<Item>);
int main() { return Wrapped{Item{42}}.item.value; }
