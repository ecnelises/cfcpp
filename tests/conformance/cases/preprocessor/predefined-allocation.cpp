/* cf-test
purpose = "Match the type and value of the default new alignment to the target size_t."
clauses = ["cpp.predefined"]
mode = "constexpr"
*/
#include <cstddef>
#include <type_traits>
static_assert(std::is_same_v<decltype(__STDCPP_DEFAULT_NEW_ALIGNMENT__), std::size_t>);
static_assert(__STDCPP_DEFAULT_NEW_ALIGNMENT__ == 16);
