/* cf-test
purpose = "Inspect an enclosing field in a nested exception specification."
clauses = ["expr.prim.id", "except.spec"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    static int f() noexcept(noexcept(n + 1)) { return 42; }
  };
};
int main() {
  using X = A::B;
  return noexcept(X::f()) ? X::f() : 3;
}
