/* cf-test
purpose = "Reject a repeated name in the same enumerator list."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace N {
enum E : int { A = 1, B = N::A, A = 3 }; // cf-fail
}
int main() { return N::B; }
