/* cf-test
purpose = "Reject a type alias found through a using-directive."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace N {
struct S {};
} // namespace N
namespace M {
using S = N::S;
}
using namespace M;
struct S s; // cf-fail
int main() { return 42; }
