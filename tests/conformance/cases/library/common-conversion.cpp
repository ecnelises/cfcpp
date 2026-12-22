/* cf-test
purpose = "A conversion function makes the scalar type available in common_type"
clauses = ["meta.trans.other","class.conv.fct"]
mode = "constexpr"
*/
#include <type_traits>
struct X {
  operator int() const { return 4; }
};
static_assert(std::is_same_v<std::common_type_t<X, int>, int>);
