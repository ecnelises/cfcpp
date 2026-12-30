/* cf-test
purpose = "A derived class can use its own private base as a qualifier."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int n = 42;
};
class D : B {
public:
  static int f() { return D::B::n; }
};
int main() { return D::f(); }
