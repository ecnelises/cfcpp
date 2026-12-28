#include <meta>
using namespace std::meta;
struct Packet;
consteval {
  define_aggregate(^^Packet,
      {data_member_spec(^^int, {.name = "value",
                               .annotations = {reflect_constant(^^int)}})});
}
