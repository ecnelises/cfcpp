/* cf-test
purpose = "A derived constructor with a required argument coexists with an inherited default constructor."
clauses = ["class.default.ctor", "class.inhctor.init"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
  B() = default;
  B(int) {}
};
struct D : B {
  using B::B;
  D(char) {}
};
int main() {
  D d{};
  return d.n;
}
