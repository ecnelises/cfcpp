/* cf-test
purpose = "Redeclaring an imported class name does not hide its tag."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct S {};
} // namespace N
using N::S;
using S = N::S;
struct S s;
int main() { return 42; }
