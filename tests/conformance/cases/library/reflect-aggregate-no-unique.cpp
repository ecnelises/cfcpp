/* cf-test
purpose = "Apply the same common sequence rule to a reflection-generated member"
reference_requires = {__cpp_lib_is_layout_compatible = 201907, __cpp_lib_reflection = 202603}
clauses = ["class.mem", "meta.reflection.define.aggregate", "dcl.attr.nouniqueaddr"]
mode = "constexpr"
years = [26]
*/
#include <meta>
#include <type_traits>
using namespace std::meta;
struct A { int n; };
struct B;
consteval {
  define_aggregate(^^B, {data_member_spec(^^int, {.name = "n", .no_unique_address = true})});
}
static_assert(!std::is_layout_compatible_v<A, B>);
static_assert(!std::is_corresponding_member(&A::n, &B::n));
