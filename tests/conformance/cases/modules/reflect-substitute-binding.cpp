/* cf-test
purpose = "Share an injected type and a template specialization across an alias, a module re-export and reflection."
clauses = ["module.import", "module.reach", "meta.reflection.substitute", "meta.reflection.queries", "meta.reflection.define.aggregate", "temp.alias", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm", "units/typed_bridge.cppm"]
*/
#include <meta>
import typed_bridge;
constexpr auto id = std::meta::substitute(^^Envelope, {^^Row});
static_assert(id == ^^Envelope<Row>);
static_assert(std::meta::template_of(id) == ^^Envelope);
using Made = [:id:];
constexpr auto wrapped = std::meta::substitute(^^Transfer, {^^Row});
static_assert(wrapped == ^^Transfer<Row, Packet<Row>>);
static_assert(std::meta::template_arguments_of(wrapped)[1] == ^^Envelope<Row>);
int main() {
  Defaulted<Row> item{Packet<Row>{Row{10, 31}}};
  Made &other = item.packet;
  return total(other.value);
}
