/* cf-test
purpose = "Define a previously declared enumeration after reopening a namespace."
clauses = ["basic.scope.pdecl", "dcl.enum"]
mode = "run"
result = 42
*/
namespace N {
enum E : int;
}
namespace N {
enum E : int { A = 40, B = ::N::A + 2 };
}
int main() { return N::B; }
