/* cf-test
purpose = "Prefer a public nested class hiding an inaccessible base name."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int n = 42;
};
class D : B {
public:
  struct B {
    static constexpr int n = 40;
  };
};
int main() { return D::B::n + 2; }
