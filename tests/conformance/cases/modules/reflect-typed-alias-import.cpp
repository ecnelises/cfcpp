/* cf-test
purpose = "Reflect aliases of a generated record through a re-export without losing their defining template or defaulted arguments."
clauses = ["module.import", "module.reach", "meta.reflection.substitute", "meta.reflection.queries", "meta.reflection.define.aggregate", "temp.alias", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm", "units/typed_bridge.cppm"]
*/
#include <meta>
import typed_bridge;
using namespace std::meta;
constexpr auto packet = substitute(^^Packet, {^^Row});
constexpr auto slot = substitute(^^Slot, {^^Row});
constexpr auto transfer = substitute(^^Defaulted, {^^Row});
static_assert(template_of(packet) == ^^Packet);
static_assert(template_arguments_of(slot)[0] == ^^Row);
static_assert(dealias(packet) == ^^Envelope<Row>);
static_assert(template_arguments_of(dealias(transfer))[1] == dealias(packet));
static_assert(slot == ^^Slot<Row>);
using Item = [:transfer:];
int main() { Item x{Packet<Row>{Row{10, 31}}}; return total(x.packet.value); }
