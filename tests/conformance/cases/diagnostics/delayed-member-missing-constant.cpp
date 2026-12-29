/* cf-test
purpose = "Require the constant once the default constructor is used."
clauses = ["dcl.fct.def.default"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct T;
template<class T> struct M {
  M() { static_assert(T::value); } // cf-fail
};
struct O {
  M<T> m;
  O() = default;
};
int main() {
  O o;
  return 42;
}
