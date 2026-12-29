/* cf-test
purpose = "Inspect the element of an enclosing array."
clauses = ["dcl.type.decltype", "expr.sizeof"]
mode = "run"
result = 42
*/
struct A {
  int n[2];
  struct B {
    int f() { return sizeof n[0] + 38; }
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
