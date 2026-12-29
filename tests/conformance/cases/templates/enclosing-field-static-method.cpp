/* cf-test
purpose = "Allow the name in an unevaluated operand of a static method."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    static int f() { return sizeof(n) + 38; }
  };
};
int main() {
  using X = A::B;
  return X::f();
}
