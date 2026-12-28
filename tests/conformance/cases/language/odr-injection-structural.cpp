/* cf-test
purpose = "Equivalent annotations can include reflected subobjects in a base and an array of unions even if the VM handle order differs."
clauses = ["temp.type", "temp.arg.nontype", "basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate", "meta.reflection.result"]
years = [26]
units = ["units/odr-injection-structural.cc"]
reference_requires = {__cpp_lib_reflection = 202603}
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Marker { info head; };
union Item {
  info type;
  int code;
};
struct Tag : Marker { Item items[2]; };
constexpr auto extra = ^^short;
struct Sample;
consteval {
  constexpr Tag tag{{^^float}, {{.code = 123456}, {.type = ^^long}}};
  define_aggregate(^^Sample,
      {data_member_spec(^^int, {.name = "n",
                                .annotations = {reflect_constant(tag)}})});
}
constexpr auto mark = extract<Tag>(annotations_of(^^Sample::n)[0]);
static_assert(mark.head == ^^float);
static_assert(mark.items[0].code == 123456 && mark.items[1].type == ^^long);
int get(Sample);
int main() { return get(Sample{42}); }
