/* cf-test
purpose = "Initialize both subobjects when two using-declarations inherit constructors."
clauses = ["class.default.ctor", "class.base.init"]
mode = "run"
result = 42
*/
struct X {
  X() = default;
  X(float) {}
};
struct B {
  int n = 42;
  B() = default;
  B(int) {}
};
struct D : X, B {
  using B::B;
  using X::X;
};
int take(D d) { return d.n; }
int main() { return take({}); }
