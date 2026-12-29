/* cf-test
purpose = "Use an unevaluated operand in a nested static initializer."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    static constexpr int x = sizeof(n);
  };
};
int main() {
  using X = A::B;
  return X::x + 38;
}
