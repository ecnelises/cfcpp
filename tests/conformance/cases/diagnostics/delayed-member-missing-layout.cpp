/* cf-test
purpose = "Diagnose sizeof on a type that remains incomplete."
clauses = ["dcl.fct.def.default"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  ~M() { static_assert(sizeof(T) >= 1); } // cf-fail
};
struct O {
  M<T> m;
  O() = default;
};
int main() {
  O o;
  return 42;
}
