/* cf-test
purpose = "Check a nondependent incomplete parameter before instantiation."
clauses = ["dcl.fct.def.general"]
mode = "diagnose"
code = "E.type.incomplete"
*/
template<class T> int f(struct S x, T) { // cf-fail
  return 42;
}
struct S {
  int n;
};
int main() { return f(S{}, 42); }
