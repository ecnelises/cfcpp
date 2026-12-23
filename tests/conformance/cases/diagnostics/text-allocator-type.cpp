/* cf-test
purpose = "Require a string allocator with the correct value type."
clauses = ["string.require"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <string>
std::basic_string<char, std::char_traits<char>, std::allocator<int>> value; // cf-fail
