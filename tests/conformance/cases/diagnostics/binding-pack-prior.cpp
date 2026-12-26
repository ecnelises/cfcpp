/* cf-test
purpose = "An existing block variable conflicts with a later structured binding pack."
clauses = ["dcl.struct.bind", "basic.scope.scope"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
struct Pair { int a, b; };
template<class T> void f(T item) {
  int rest;
  auto [x, ...rest] = item; // cf-fail
}
void use() { f(Pair{}); }
