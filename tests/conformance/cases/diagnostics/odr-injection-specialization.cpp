/* cf-test
purpose = "Compare member types of generated specializations with identical field names and layout."
clauses = ["basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate", "temp.expl.spec"]
years = [26]
units = ["units/odr-injection-specialization.cc"]
mode = "diagnose"
code = "E.odr.ifndr.injection"
*/
#include <meta>
using namespace std::meta;
template<class T> struct Box { T value; };
consteval {
  define_aggregate(^^Box<int>, // cf-fail
                   {data_member_spec(^^unsigned, {.name = "value"})});
}
