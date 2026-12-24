/* cf-test
purpose = "Use a string view as the assertion message."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <string_view>
static_assert(false, std::string_view("hello")); // cf-fail
int main() { return 42; }
