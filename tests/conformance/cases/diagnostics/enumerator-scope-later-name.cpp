/* cf-test
purpose = "Reject a reference to a later enumerator."
clauses = ["basic.scope.pdecl", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
enum E : int { A = N::B, B = 42 }; // cf-fail
}
int main() { return N::A; }
