/* cf-test
purpose = "Require matching character types in basic_string and its traits."
clauses = ["string.require"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <string>
std::basic_string<char, std::char_traits<wchar_t>> value; // cf-fail
