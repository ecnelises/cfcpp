/* cf-test
purpose = "Index and type access preserve the cv and reference categories of the variant"
clauses = ["variant.get"]
mode = "constexpr"
*/
#include <variant>
using V = std::variant<int, long>;
static_assert(
    std::is_same_v<decltype(std::get<0>(std::declval<V &>())), int &>);
static_assert(
    std::is_same_v<decltype(std::get<long>(std::declval<const V &>())),
                   const long &>);
static_assert(
    std::is_same_v<decltype(std::get<1>(std::declval<V &&>())), long &&>);
static_assert(
    std::is_same_v<decltype(std::get<int>(std::declval<const V &&>())),
                   const int &&>);
static_assert(
    std::is_same_v<decltype(std::get_if<int>(std::declval<const V *>())),
                   const int *>);
