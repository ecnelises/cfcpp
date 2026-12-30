/* cf-test
purpose = "Honor a friend function's access to the inherited name."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int n = 42;
};
class D : B {
  friend int main();
};
int main() { return D::B::n; }
