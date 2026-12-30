/* cf-test
purpose = "Inject the name from an unnamed enum into its enclosing namespace."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "run"
result = 42
*/
namespace N {
enum { A = 40, B = N::A + 2 };
}
int main() { return N::B; }
