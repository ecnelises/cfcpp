/* cf-test
purpose = "Instantiating common_view directly with a common base violates the class constraint."
clauses = ["range.common.overview", "range.common.view"]
mode = "diagnose"
code = "E.template"
*/
#include <ranges>
using View = std::ranges::subrange<int*>;
std::ranges::common_view<View> invalid; // cf-fail
