/* cf-test
purpose = "Search enclosing records through a nested lambda."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f() {
      return [] { return sizeof(n) + 38; }();
    }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
