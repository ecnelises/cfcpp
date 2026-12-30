/* cf-test
purpose = "Preserve access in a member function of the nested class."
clauses = ["basic.scope.class"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
};
class Outer {
  struct Inner;

public:
  static int f();
};
struct Outer::Inner : B {
  int get();
};
int Outer::Inner::get() { return n; }
int Outer::f() { return Inner{}.get(); }
int main() { return Outer::f(); }
