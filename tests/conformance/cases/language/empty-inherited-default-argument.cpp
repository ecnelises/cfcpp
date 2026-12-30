/* cf-test
purpose = "Initialize a value parameter when a base constructor can omit its argument."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
  B(int a = 42) : n(a) {}
};
struct D : B {
  using B::B;
};
int take(D d) { return d.n; }
int main() { return take({}); }
