/* cf-test
purpose = "Require matching character types in basic_string_view and its traits."
clauses = ["string.view"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <string>
std::basic_string_view<char, std::char_traits<wchar_t>> value; // cf-fail
