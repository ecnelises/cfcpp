/* cf-test
purpose = "An empty characteristic sequence is different from the absence of an injected definition."
clauses = ["basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate"]
years = [26]
units = ["units/odr-injection-empty.cc"]
mode = "diagnose"
code = "E.odr.ifndr.injection"
*/
#include <meta>
using namespace std::meta;
struct Packet;
consteval {
  define_aggregate(^^Packet, {}); // cf-fail
}
