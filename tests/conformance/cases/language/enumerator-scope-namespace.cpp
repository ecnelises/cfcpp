/* cf-test
purpose = "Use a namespace-qualified enumerator in the following initializer."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "run"
result = 42
*/
namespace N {
enum E : int { A = 40, B = N::A + 2 };
}
int main() { return N::B; }
