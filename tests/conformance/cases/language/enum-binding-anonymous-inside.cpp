/* cf-test
purpose = "Access a private unnamed enumeration from inside the class."
clauses = ["class.access", "dcl.enum"]
mode = "run"
result = 42
*/
class A {
  enum { v = 42 };

public:
  static int f() { return A::v; }
};
int main() { return A::f(); }
