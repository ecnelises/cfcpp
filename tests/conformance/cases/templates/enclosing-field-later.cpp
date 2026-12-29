/* cf-test
purpose = "Consider a later inner member in a complete-class context."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f() { return sizeof(n) + 34; }
    double n;
  };
};
int main() {
  using X = A::B;
  return X{}.f();
}
