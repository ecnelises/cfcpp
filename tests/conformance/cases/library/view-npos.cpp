/* cf-test
purpose = "A failed search returns npos, while an empty needle matches at the end."
clauses = ["string.view.find"]
mode = "constexpr"
*/
#include <string_view>
constexpr std::string_view v = "abc";
static_assert(v.find("abc", 1) == std::string_view::npos);
static_assert(v.find("", 3) == 3);
