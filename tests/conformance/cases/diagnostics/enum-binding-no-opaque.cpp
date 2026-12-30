/* cf-test
purpose = "Require a prior declaration for a qualified definition."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct A {};
enum A::E { v }; // cf-fail
int main() { return 42; }
