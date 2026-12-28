/* cf-test
purpose = "Reflect distinct name-independent fields of an imported class by declaration order."
clauses = ["meta.reflection.member.queries", "basic.scope.scope", "module.import"]
years = [26]
units = ["units/independent_data.cppm"]
reference_requires = {__cpp_lib_reflection = 202603}
mode = "run"
result = 42
*/
#include <meta>
import independent_data;
using namespace std::meta;
constexpr auto fields = std::define_static_array(
    nonstatic_data_members_of(^^Data, access_context::current()));
static_assert(fields.size() == 2);
constexpr auto first = fields[0];
constexpr auto second = fields[1];
static_assert(first != second);
static_assert(identifier_of(first) == "_" && identifier_of(second) == "_");
static_assert(type_of(first) == ^^int);
static_assert(type_of(second) == ^^long);
int main() {
  Data d{17, 25};
  return d.[:first:] + d.[:second:];
}
