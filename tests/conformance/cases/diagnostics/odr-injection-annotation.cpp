/* cf-test
purpose = "Distinguish different reflected types in annotations even when they use equal local handle numbers."
clauses = ["basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate"]
years = [26]
units = ["units/odr-injection-annotation.cc"]
mode = "diagnose"
code = "E.odr.ifndr.injection"
*/
#include <meta>
using namespace std::meta;
struct Packet;
consteval {
  define_aggregate(^^Packet, // cf-fail
      {data_member_spec(^^int, {.name = "value",
                               .annotations = {reflect_constant(^^long)}})});
}
