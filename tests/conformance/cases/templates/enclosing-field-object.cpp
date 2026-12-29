/* cf-test
purpose = "Permit an evaluated member access through an explicit outer object."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f(A a) { return a.n; }
  };
};
int main() {
  using X = A::B;
  return X{}.f(A{42});
}
