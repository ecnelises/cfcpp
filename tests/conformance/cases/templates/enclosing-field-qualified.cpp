/* cf-test
purpose = "The explicitly qualified spelling still works."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    decltype(A::n) x;
  };
};
int main() {
  using X = A::B;
  return X{42}.x;
}
