/* cf-test
purpose = "A partially specified element type leaves array bound deduction to the braced list."
clauses = ["array.creation","temp.deduct.call"]
mode = "constexpr"
*/
#include <array>
#include <type_traits>
constexpr auto a = std::to_array<long>({10,32});
static_assert(std::is_same_v<decltype(a),const std::array<long,2>>);
static_assert(a[0]+a[1]==42);
