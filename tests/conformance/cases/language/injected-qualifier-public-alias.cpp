/* cf-test
purpose = "Allow a public alias that names a privately inherited class."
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
int main() { return D::X::n; }
