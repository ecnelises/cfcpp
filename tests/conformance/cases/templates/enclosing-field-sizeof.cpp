/* cf-test
purpose = "Find an enclosing field in sizeof in an inner member function."
clauses = ["expr.prim.id"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f() { return sizeof(n) + 38; }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
