/* cf-test
purpose = "The enclosing array does not decay in decltype."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct A {
  int n[2];
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  return X{{40, 42}}.x[1];
}
