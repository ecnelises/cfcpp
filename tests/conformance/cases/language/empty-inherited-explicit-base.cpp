/* cf-test
purpose = "An explicit base default constructor does not make the derived implicit constructor explicit."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "run"
result = 42
*/
struct B {
  int n;
  explicit B(int x = 42) : n(x) {}
};
struct D : B {
  using B::B;
};
D get() { return {}; }
int main() { return get().n; }
