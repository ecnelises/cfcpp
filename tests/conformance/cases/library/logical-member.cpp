/* cf-test
purpose = "Logical composition exposes nested member types of the predicate supplying the result"
clauses = ["meta.logical"]
mode = "constexpr"
*/
#include <type_traits>
struct A {
  static constexpr int value = 0;
  using type = long;
};
struct No;
using U = std::conjunction<std::true_type, A, No>;
static_assert(std::is_same_v<typename U::type, long>);
