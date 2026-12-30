/* cf-test
purpose = "Reject a scoped key in an elaborated reference."
clauses = ["dcl.type.elab", "dcl.enum"]
mode = "diagnose"
code = "E.type.elaborated"
*/
enum class E { v = 42 };
enum class E x = E::v; // cf-fail
int main() { return int(x); }
