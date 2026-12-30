/* cf-test
purpose = "Direct-list-initialization can call an explicit derived constructor."
clauses = ["class.default.ctor", "dcl.init.list"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
  B() {}
  B(int) {}
};
struct D : B {
  using B::B;
  explicit D() {}
};
int main() {
  D d{};
  return d.n;
}
