/* cf-test
purpose = "An incomplete const result cannot be cured by a later definition."
clauses = ["dcl.fct.def.general"]
mode = "diagnose"
code = "E.type.incomplete"
*/
template<class T> const struct S f(T x) { // cf-fail
  return {x};
}
struct S {
  int n;
};
int main() { return 42; }
