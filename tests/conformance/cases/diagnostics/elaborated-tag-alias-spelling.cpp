/* cf-test
purpose = "A same-spelled alias for a class in another namespace is still a typedef."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace N {
struct S {
  int n;
};
} // namespace N
using S = N::S;
struct S *p; // cf-fail
int main() { return 42; }
