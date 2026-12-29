/* cf-test
purpose = "Follow the cleanup request through a helper."
clauses = ["dcl.fct.def.default"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  ~M() { destroy(); }
  void destroy() { T t; } // cf-fail
};
struct O {
  M<T> m;
  O() = default;
};
int main() {
  O o;
  return 42;
}
