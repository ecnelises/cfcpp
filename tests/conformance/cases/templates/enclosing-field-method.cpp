/* cf-test
purpose = "Stop at a nearer member function."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    static int n() { return 42; }
    int f() { return n(); }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
