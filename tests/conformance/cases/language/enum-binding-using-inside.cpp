/* cf-test
purpose = "Use a private enum in a local using-declaration in a member."
clauses = ["class.access", "namespace.udecl"]
mode = "run"
result = 42
*/
struct A {
private:
  enum E { v = 42 };

public:
  static int f() {
    using E::v;
    return v;
  }
};
int main() { return A::f(); }
