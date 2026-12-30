/* cf-test
purpose = "Restore namespace scope before parsing a following declarator."
clauses = ["basic.scope.class"]
mode = "run"
result = 42
*/
class O {
  struct X;
  struct B {
    int n = 42;
  };

public:
  static int f();
};
struct O::X : O::B{} * p;
int O::f() {
  X x;
  return x.n;
}
int main() { return O::f(); }
