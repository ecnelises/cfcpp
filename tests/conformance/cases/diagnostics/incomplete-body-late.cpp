/* cf-test
purpose = "Keep the first implicit use when checking for late explicit specialization."
clauses = ["temp.inst", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct X;
template<class T> struct A {
  static constexpr int f() { return 42; }
};
int f() { return A<X>::f(); }
struct X {
  int x;
};
template<> constexpr int A<X>::f() { return 42; } // cf-fail
int main() { return f(); }
