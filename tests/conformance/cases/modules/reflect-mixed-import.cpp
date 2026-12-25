/* cf-test
purpose = "Bind a generated row, a converted constant and an omitted argument across a re-export before selecting the constrained alias."
clauses = ["module.import", "module.reach", "meta.reflection.substitute", "meta.reflection.queries", "meta.reflection.define.aggregate", "temp.alias", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm", "units/mixed_bridge.cppm"]
*/
#include <meta>
import mixed_bridge;
using namespace std::meta;
static_assert(!can_substitute(^^Packet, {^^Row, reflect_constant(0)}));
constexpr auto r = substitute(^^Packet, {^^Row, reflect_constant(1u)});
static_assert(r == ^^Packet<Row, 1, 2>);
static_assert(template_arguments_of(r)[2] == reflect_constant(2));
static_assert(dealias(r) == ^^Block<Row, 2>);
constexpr auto n = substitute(^^width, {^^Row, reflect_constant(1)});
static_assert(n == ^^width<Row, 1>);
using Made = [:r:];
int main() {
  Made b{Row{20, 19}};
  Packet<Row, 1> &a = b;
  return total(a.row) + [:n:];
}
