/* cf-test
purpose = "Reject a collision with an earlier namespace variable."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace N {
constexpr int A = 2;
enum E : int { A = 1, B = N::A }; // cf-fail
} // namespace N
int main() { return N::B; }
