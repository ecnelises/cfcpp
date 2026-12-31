/* cf-test
purpose = "Reject sizeof on an incomplete class in a required local constant expression."
clauses = ["temp.inst", "expr.sizeof"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return sizeof(T) + 38; } // cf-fail
};
int test() {
  constexpr int v = A<X>::f();
  static_assert(v == 42);
  return v;
}
struct X {
  int i;
};
int main() { return test(); }
