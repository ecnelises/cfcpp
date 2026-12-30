/* cf-test
purpose = "Reject a name already introduced by another enum in the same namespace."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace Q {
enum A { X = 40 };
enum B { X = 42 }; // cf-fail
} // namespace Q
int main() { return Q::X; }
