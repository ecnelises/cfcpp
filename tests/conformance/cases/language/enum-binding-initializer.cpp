/* cf-test
purpose = "Read a prior private enumerator by its class-qualified name."
clauses = ["class.access", "basic.scope.pdecl"]
mode = "run"
result = 42
*/
class A {
  enum E { v = 41, w = A::v + 1 };

public:
  static int f() { return w; }
};
int main() { return A::f(); }
