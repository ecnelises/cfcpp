/* cf-test
purpose = "Use a standard character array as the assertion message."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <array>
static_assert(false, std::array<char, 3>{'Y', 'e', 's'}); // cf-fail
int main() { return 42; }
