/* cf-test
purpose = "Find a static member through an accessible injected base name."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int n = 42;
};
struct D : B {};
int main() { return D::B::n; }
