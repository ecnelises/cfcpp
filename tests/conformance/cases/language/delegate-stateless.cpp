/* cf-test
purpose = "A constexpr member can be called on a parameter without reading its value"
clauses = ["expr.const","expr.call"]
mode = "run"
result = 42
*/
struct A {
  int n;
  constexpr int get() const { return 42; }
};
int foo(A a) {
  static_assert(a.get() == 42);
  return a.get();
}
int main() { return foo(A{7}); }
