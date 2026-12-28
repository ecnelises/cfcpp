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
  constexpr Tag tag{{^^float}, {{.code = 123456}, {.type = ^^long}}};
  define_aggregate(^^Sample,
      {data_member_spec(^^int, {.name = "n",
                                .annotations = {reflect_constant(tag)}})});
}
int get(Sample value) { return value.n; }
