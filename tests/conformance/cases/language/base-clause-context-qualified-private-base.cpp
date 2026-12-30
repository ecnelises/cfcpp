/* cf-test
purpose = "Derive from a private class nested in the same enclosing class."
clauses = ["basic.scope.class"]
mode = "run"
result = 42
*/
class Outer {
  struct Inner;
  struct B {
    int n = 42;
  };

public:
  static int run();
};
struct Outer::Inner : Outer::B {};
int Outer::run() { return Inner{}.n; }
int main() { return Outer::run(); }
