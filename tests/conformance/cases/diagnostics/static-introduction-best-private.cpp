/* cf-test
purpose = "Reject a better private overload despite a public alternative."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
protected:
  static int f(int n) { return n + 1; }
};
struct B {
public:
  static int f(double) { return 9; }
};
struct D : private A, private B {
public:
  using A::f;

private:
  using B::f;
};
int main() { return D::f(1.0); } // cf-fail
