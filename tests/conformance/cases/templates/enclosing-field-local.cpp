/* cf-test
purpose = "A block variable takes precedence over the enclosing class."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f() {
      int n = 42;
      return n;
    }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
