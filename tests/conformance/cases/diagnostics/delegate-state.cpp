/* cf-test
purpose = "A parameter with an unknown value cannot provide member data for a constant expression"
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct A {
  int n;
  constexpr int get() const {
    return n; // cf-fail
  }
};
int foo(A a) {
  static_assert(a.get() == 42);
  return 0;
}
int main() { return foo(A{42}); }
