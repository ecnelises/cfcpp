/* cf-test
purpose = "Injection compares the resulting descriptions across type aliases, constant expressions and unrelated intervening reflections."
clauses = ["basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate"]
years = [26]
units = ["units/odr-injection-description.cc"]
reference_requires = {__cpp_lib_reflection = 202603}
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Packet;
constexpr auto unrelated = ^^long;
using Field = int;
consteval {
  auto first = reflect_constant(^^int);
  auto second = reflect_constant(6 * 7);
  auto spec = data_member_spec(^^Field, {
      .name = "value", .annotations = {first, second}});
  define_aggregate(^^Packet, {spec});
}
int read(Packet);
int main() { return read(Packet{42}); }
