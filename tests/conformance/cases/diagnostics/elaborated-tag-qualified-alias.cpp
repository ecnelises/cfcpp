/* cf-test
purpose = "Inspect the terminal name of a qualified elaborated type."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace N {
struct S {
  int n;
};
using Alias = S;
} // namespace N
struct A {
  struct N::Alias *p; // cf-fail
};
int main() { return 42; }
