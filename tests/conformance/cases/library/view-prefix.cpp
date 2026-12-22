/* cf-test
purpose = "Removing a prefix changes the view and offsets returned by find without copying the characters."
clauses = ["string.view.modifiers","string.view.find"]
mode = "constexpr"
*/
#include <string_view>
constexpr bool test() {
    std::string_view s = "123xy";
    auto* before = s.data();
    s.remove_prefix(2);
    return s.data() == before + 2 && s.size() == 3 && s.find("xy") == 1;
}
static_assert(test());
