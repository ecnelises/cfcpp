/* cf-test
purpose = "Union layout comparison matches member types in any order and preserves multiplicity."
clauses = ["meta.rel","class.mem"]
mode = "constexpr"
*/
#include <type_traits>
union A {
  int n;
  float f;
  char a;
};
union B {
  char b;
  int m;
  float g;
};
union C {
  float x;
  float y;
  int z;
};
static_assert(std::is_layout_compatible_v<A, B> &&
              !std::is_layout_compatible_v<A, C>);
