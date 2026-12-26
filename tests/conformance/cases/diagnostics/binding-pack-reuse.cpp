/* cf-test
purpose = "An empty structured binding pack still declares its name in the block."
clauses = ["dcl.struct.bind", "basic.scope.scope"]
mode = "diagnose"
code = "E.decl.redefinition"
years = [26]
*/
struct Pair { int a, b; };
template<class T> int f(T item) {
  auto [a, ...rest, b] = item;
  int rest = 0; // cf-fail
  return a + b;
}
int x = f(Pair{});
