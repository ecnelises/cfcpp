/* cf-test
purpose = "Do not create a provisional variable before its own value is known."
clauses = ["dcl.enum", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
enum E : int { A = N::A, B = 42 }; // cf-fail
}
int main() { return N::B; }
