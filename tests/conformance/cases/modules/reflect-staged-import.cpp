/* cf-test
purpose = "Isolate a staged aggregate while substituting imported module templates through reflection"
clauses = ["module.import", "expr.const.reflect", "meta.reflection.define.aggregate", "meta.reflection.substitute", "meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm", "units/typed_bridge.cppm"]
*/
#include <meta>
import typed_bridge;
using namespace std::meta;
struct Local;
consteval {
  define_aggregate(^^Local, {data_member_spec(^^int, {.name = "extra"})});
  if (is_complete_type(^^Local))
    throw 1;
  try {
    (void)size_of(^^Local);
    throw 2;
  } catch (const exception &) {
  }
  if (substitute(^^Envelope, {^^Row}) != ^^Envelope<Row>)
    throw 3;
}
static_assert(is_complete_type(^^Local));
static_assert(size_of(^^Local) == sizeof(int));
int main() {
  Defaulted<Row> item{Packet<Row>{Row{10, 29}}};
  Local local{2};
  return total(item.packet.value) + local.extra;
}
