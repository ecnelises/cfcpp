/* cf-test
purpose = "Do not defer a static assertion until class completion."
clauses = ["temp.inst", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return sizeof(T) + 38; } // cf-fail
};
int test() {
  static_assert(A<X>::f() == 42);
  return 42;
}
struct X {
  int i;
};
int main() { return test(); }
