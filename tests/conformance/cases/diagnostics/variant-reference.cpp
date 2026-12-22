/* cf-test
purpose = "A variant may not contain a reference alternative"
clauses = ["variant.variant"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <variant>
std::variant<int, int &> bad; // cf-fail
