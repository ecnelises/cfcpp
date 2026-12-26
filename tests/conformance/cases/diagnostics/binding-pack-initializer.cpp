/* cf-test
purpose = "A binding pack cannot refer to an outer variable of the same name in its initializer."
clauses = ["dcl.struct.bind", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.binding.initializer"
years = [26]
*/
struct Pair { int a, b; };
template<class T> void f(T item) {
  {
    auto [...item] = item; // cf-fail
  }
}
void use() { f(Pair{}); }
