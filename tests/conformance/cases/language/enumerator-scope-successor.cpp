/* cf-test
purpose = "Use an implicitly incremented enumerator through the enclosing namespace."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
namespace N {
enum E : int { A = 39, B = N::A + 2, C, D = ::N::C };
}
int main() { return N::D; }
