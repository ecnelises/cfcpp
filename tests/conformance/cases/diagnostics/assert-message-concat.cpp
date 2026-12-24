/* cf-test
purpose = "Read a concatenation of strings before temporary cleanup."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <string>
static_assert(false, std::string("abc") + "xyz"); // cf-fail
int main() { return 42; }
