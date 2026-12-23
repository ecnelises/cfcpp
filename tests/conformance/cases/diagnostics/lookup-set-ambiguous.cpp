/* cf-test
purpose = "Diagnose equal overloads from two namespaces."
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
int call(int);
}
namespace b {
int call(int);
}
int main() {
  using namespace a;
  using namespace b;
  return call(0); // cf-fail
}
