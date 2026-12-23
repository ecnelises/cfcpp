/* cf-test
purpose = "Distinct enums are layout compatible with one another when their underlying types agree."
clauses = ["meta.rel","dcl.enum"]
mode = "constexpr"
*/
#include <type_traits>
enum class A : unsigned char {};
enum B : unsigned char {};
static_assert(std::is_layout_compatible_v<A, B> &&
              !std::is_layout_compatible_v<A, unsigned char>);
