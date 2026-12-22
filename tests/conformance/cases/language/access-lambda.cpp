/* cf-test
purpose = "A capturing lambda in a member retains access to the enclosing class."
clauses = ["class.access","expr.prim.lambda"]
mode = "run"
result = 42
*/
class X {
  int n = 42;

public:
  int f() {
    auto g = [this]() { return n; };
    return g();
  }
};
int main() {
  X x;
  return x.f();
}
