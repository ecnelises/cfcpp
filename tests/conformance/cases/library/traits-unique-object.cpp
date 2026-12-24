/* cf-test
purpose = "Check value bits across arrays, bases, bit-fields and unions"
clauses = ["meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Empty {};
struct Packed : Empty {
  int i;
  short s[2];
};
struct Padded {
  char c;
  int i;
};
struct Bits {
  unsigned a : 7;
  unsigned b : 25;
};
struct Gap {
  unsigned a : 7;
  unsigned : 1;
  unsigned b : 24;
};
union Good {
  int i;
  unsigned u;
};
union Bad {
  int i;
  char c;
};
using std::has_unique_object_representations_v;
static_assert(__cpp_lib_has_unique_object_representations >= 201606L);
static_assert(has_unique_object_representations_v<int[]>);
static_assert(has_unique_object_representations_v<Packed[3]>);
static_assert(has_unique_object_representations_v<Bits>);
static_assert(has_unique_object_representations_v<Good>);
static_assert(!has_unique_object_representations_v<Bad>);
static_assert(!has_unique_object_representations_v<Gap>);
static_assert(!has_unique_object_representations_v<Empty>);
static_assert(!has_unique_object_representations_v<Padded>);
static_assert(!has_unique_object_representations_v<double>);
static_assert(!has_unique_object_representations_v<int &>);
int main() { return 42; }
