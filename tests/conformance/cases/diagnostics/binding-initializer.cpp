/* cf-test
purpose = "A name in the binding list hides an outer name while parsing its own initializer."
clauses = ["dcl.struct.bind", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.binding.initializer"
*/
struct Pair { int a, b; };
void f(Pair item) {
  {
    auto [item, other] = item; // cf-fail
  }
}
