/* cf-test
purpose = "Deduce a placeholder result at the call before the argument is complete."
clauses = ["temp.inst", "dcl.spec.auto"]
mode = "diagnose"
code = "E.template"
*/
struct X;
template<class T> struct A {
  static constexpr auto f() { return sizeof(T) + 38; } // cf-fail
};
int f() { return A<X>::f(); }
struct X {
  int x;
};
int main() { return f(); }
