/* cf-test
purpose = "Find an unqualified private base in the enclosing class."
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
struct Outer::Inner : B {};
int Outer::run() { return Inner{}.n; }
int main() { return Outer::run(); }
