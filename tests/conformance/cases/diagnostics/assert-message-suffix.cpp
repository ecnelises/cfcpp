/* cf-test
purpose = "Parse a user-defined string literal as a message expression."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <string_view>
using namespace std::literals;
static_assert(false, "hello"sv); // cf-fail
int main() { return 42; }
