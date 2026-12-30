/* cf-test
purpose = "Look up each direct base in the derived class's enclosing class."
clauses = ["basic.scope.class"]
mode = "run"
result = 42
*/
class O {
  struct X;
  struct L {
    int n = 40;
  };
  struct R {
    int m = 2;
  };

public:
  static int f();
};
struct O::X : L, R {};
int O::f() {
  X x;
  return x.n + x.m;
}
int main() { return O::f(); }
