/* cf-test
purpose = "A qualified definition needs a declaration in the named namespace."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {}
struct N::X { // cf-fail
  int n;
};
int main() { return 42; }
