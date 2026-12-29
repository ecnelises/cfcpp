/* cf-test
purpose = "A nearer static data member can be evaluated."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    static constexpr int n = 42;
    int f() { return n; }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
