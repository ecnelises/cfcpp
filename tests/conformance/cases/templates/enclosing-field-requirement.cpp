/* cf-test
purpose = "Find the field in an expression requirement."
clauses = ["expr.prim.id", "expr.prim.req"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    static bool f() {
      return requires { n + 2; };
    }
  };
};
int main() {
  using X = A::B;
  return X::f() ? 42 : 0;
}
