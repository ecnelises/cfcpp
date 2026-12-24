/* cf-test
purpose = "Release dynamic message storage after reading its contents."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <string>
static_assert(false, std::string("a string message exceeding inline storage")); // cf-fail
int main() { return 42; }
