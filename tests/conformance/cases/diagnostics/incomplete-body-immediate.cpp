/* cf-test
purpose = "Preserve the instantiation point of a consteval call."
clauses = ["temp.inst", "dcl.constexpr"]
mode = "diagnose"
code = "E.template"
*/
struct X;
template<class T> struct A {
  static consteval int f() { return sizeof(T) + 38; } // cf-fail
};
int f() { return A<X>::f(); }
struct X {
  int x;
};
int main() { return f(); }
