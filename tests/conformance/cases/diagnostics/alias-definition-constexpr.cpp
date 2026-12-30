/* cf-test
purpose = "Reject a constexpr declaration specifier in a defining-type-id."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.alias.specifier"
*/
using A = constexpr int; // cf-fail
int main() { return 42; }
