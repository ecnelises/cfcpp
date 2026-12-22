/* cf-test
purpose = "Common comparison categories retain the weakest ordering guarantee and detect non-category types."
clauses = ["cmp.common","cmp.result","cmp.alg"]
mode = "constexpr"
*/
#include <compare>
#include <type_traits>
using S=std::strong_ordering;
using P=std::partial_ordering;
using W=std::weak_ordering;
static_assert(std::is_same_v<std::common_comparison_category_t<>, S>);
static_assert(std::is_same_v<std::common_comparison_category_t<W,S>, W>);
static_assert(std::is_same_v<std::common_comparison_category_t<S,P,W>, P>);
static_assert(std::is_same_v<std::common_comparison_category_t<int,W>, void>);
static_assert(std::is_same_v<std::compare_three_way_result_t<double>, P>);
static_assert(std::compare_three_way{}(3,4)<0);
