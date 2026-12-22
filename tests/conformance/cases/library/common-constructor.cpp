/* cf-test
purpose = "A non-explicit converting constructor can determine the common type"
clauses = ["meta.trans.other","class.conv.ctor"]
mode = "constexpr"
*/
#include <type_traits>
struct X {
  X(int);
};
static_assert(std::is_same_v<std::common_type_t<int, X>, X>);
