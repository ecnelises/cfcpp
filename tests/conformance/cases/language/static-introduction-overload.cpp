/* cf-test
purpose = "Pick the publicly introduced overload even when a private overload is viable."
clauses = ["namespace.udecl", "class.member.lookup"]
mode = "run"
result = 42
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
int main() { return D::f(41); }
