/* cf-test
purpose = "Check the member constructor when default construction is used."
clauses = ["dcl.fct.def.default"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  M() { T t; } // cf-fail
};
struct O {
  M<T> m;
  O() = default;
};
int main() {
  O o;
  return 42;
}
