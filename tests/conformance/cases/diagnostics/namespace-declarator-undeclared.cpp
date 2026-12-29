/* cf-test
purpose = "A qualified definition cannot introduce a new function."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace N {}
int N::no_decl(int v) { // cf-fail
  return v;
}
int main() { return N::no_decl(42); }
