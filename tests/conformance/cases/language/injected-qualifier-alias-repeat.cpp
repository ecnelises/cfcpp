/* cf-test
purpose = "Use the injected name of the class designated by a public alias."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int n = 42;
};
class D : B {
public:
  using X = B;
};
int main() { return D::X::B::n; }
