/* cf-test
purpose = "Different reflections in the active union member must change the characteristic sequence even at identical VM handle positions."
clauses = ["temp.type", "temp.arg.nontype", "basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate", "meta.reflection.result"]
years = [26]
units = ["units/odr-injection-structural.cc"]
mode = "diagnose"
code = "E.odr.ifndr.injection"
*/
#include <meta>
using namespace std::meta;
struct Marker { info head; };
union Item {
  info type;
  int code;
};
struct Tag : Marker { Item items[2]; };
struct Sample;
consteval {
  constexpr Tag tag{{^^float}, {{.code = 123456}, {.type = ^^char}}};
  define_aggregate(^^Sample, // cf-fail
      {data_member_spec(^^int, {.name = "n",
                                .annotations = {reflect_constant(tag)}})});
}
