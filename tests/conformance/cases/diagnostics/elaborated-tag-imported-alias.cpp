/* cf-test
purpose = "A using-declaration naming a type alias keeps the alias identity."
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
using M::S;
struct S s; // cf-fail
int main() { return 42; }
