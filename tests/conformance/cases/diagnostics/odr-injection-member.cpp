/* cf-test
purpose = "Different generated member names conflict even when the layout and member types agree."
clauses = ["basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate"]
years = [26]
units = ["units/odr-injection-member.cc"]
mode = "diagnose"
code = "E.odr.ifndr.injection"
*/
#include <meta>
using namespace std::meta;
struct Packet;
consteval {
  define_aggregate(^^Packet, {data_member_spec(^^int, {.name = "other"})}); // cf-fail
}
