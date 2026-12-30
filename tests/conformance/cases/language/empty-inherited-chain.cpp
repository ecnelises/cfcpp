/* cf-test
purpose = "Propagate default initialization across two levels of inheriting constructors."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "run"
result = 42
*/
struct A {
  int n = 42;
  A() = default;
  A(int) {}
};
struct B : A {
  using A::A;
};
struct D : B {
  using B::B;
};
int take(const D &d) { return d.n; }
int main() { return take({}); }
