/* cf-test
purpose = "Access a protected base type from a derived declaration."
clauses = ["dcl.type.elab", "class.access.base"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E { v = 42 };
};
struct D : A {
  static enum A::E f() { return v; }
};
int main() { return int(D::f()); }
