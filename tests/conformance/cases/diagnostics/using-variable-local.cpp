/* cf-test
purpose = "Introducing a variable into a block must respect prior local declarations."
clauses = ["namespace.udecl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace a {
int n;
}
int main() {
  int n = 0;
  using a::n; // cf-fail
  return n;
}
