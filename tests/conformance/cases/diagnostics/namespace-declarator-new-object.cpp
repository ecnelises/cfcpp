/* cf-test
purpose = "A qualified definition cannot introduce a variable."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace N {}
int N::x = 42; // cf-fail

int main() { return N::x; }
