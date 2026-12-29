/* cf-test
purpose = "A const inner member can inspect the enclosing field type."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f() const { return sizeof((n)) + 38; }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
