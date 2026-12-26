/* cf-test
purpose = "A binding pack and an ordinary binding cannot introduce the same name."
clauses = ["dcl.struct.bind", "basic.scope.scope"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
struct Pair { int a, b; };
template<class T> void f(T item) {
  auto [x, ...x] = item; // cf-fail
}
void use() { f(Pair{}); }
