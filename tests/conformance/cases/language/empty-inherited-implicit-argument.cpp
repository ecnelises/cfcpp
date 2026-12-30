/* cf-test
purpose = "Prefer a base constructor with a default argument when the using-declaration comes last."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
  B(int v = 42) : n(v) {}
};
struct D : B {
  D(int, int);
  using B::B;
};
int main() {
  D d{};
  return d.n;
}
