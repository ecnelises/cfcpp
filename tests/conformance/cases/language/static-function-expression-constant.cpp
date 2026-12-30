/* cf-test
purpose = "Resolve a single static callback in a constant member function."
clauses = ["expr.const", "dcl.spec.auto"]
mode = "run"
result = 42
*/
struct B {};
struct A : B {
  static constexpr int f(int x) { return x + 1; }
  constexpr int run() {
    auto fn = f;
    return fn(41);
  }
};
static_assert(A{}.run() == 42);
int main() { return A{}.run(); }
