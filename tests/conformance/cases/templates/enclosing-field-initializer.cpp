/* cf-test
purpose = "Use an unevaluated field in a default member initializer."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int x = sizeof(n);
  };
};
int main() {
  using X = A::B;
  return X{}.x + 38;
}
