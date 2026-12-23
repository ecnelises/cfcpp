/* cf-test
purpose = "Standard-layout types include arrays of scalar and standard-layout class elements."
clauses = ["meta.unary.prop","class.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct S {
  int n;
};
union U {
  int n;
};
static_assert(std::is_standard_layout_v<int[]> &&
              std::is_standard_layout_v<int S::*> &&
              std::is_standard_layout_v<S[2]> &&
              std::is_standard_layout_v<const S> &&
              std::is_standard_layout_v<U>);
static_assert(!std::is_standard_layout_v<int &> &&
              !std::is_standard_layout_v<void> &&
              !std::is_standard_layout_v<int()>);
