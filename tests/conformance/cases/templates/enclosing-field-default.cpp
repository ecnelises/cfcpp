/* cf-test
purpose = "Inspect the field in a default argument."
clauses = ["expr.prim.id", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f(int x = sizeof(n)) { return x + 38; }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
