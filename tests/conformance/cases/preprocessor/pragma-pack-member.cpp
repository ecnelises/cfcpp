/* cf-test
purpose = "The current packing is sampled at each member declarator delimiter."
clauses = ["cpp.pragma", "class.mem"]
mode = "constexpr"
*/
#include <cstddef>
struct Mixed {
  char tag;
#pragma pack(push, 1)
  int first,
#pragma pack(pop)
      second;
};
struct Changes {
  char tag;
#pragma pack(push, 1)
  int first
#pragma pack(pop)
  ;
};
static_assert(offsetof(Mixed, first) == 1);
static_assert(offsetof(Mixed, second) == 8);
static_assert(sizeof(Mixed) == 12 && alignof(Mixed) == 4);
static_assert(offsetof(Changes, first) == 4);
