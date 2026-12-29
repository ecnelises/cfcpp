/* cf-test
purpose = "A matching using-declaration makes the actual class name available."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct S {};
} // namespace N
using S = N::S;
using N::S;
struct S s;
int main() { return 42; }
