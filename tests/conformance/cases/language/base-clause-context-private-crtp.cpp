/* cf-test
purpose = "Use the private nested class as its own qualified base template argument."
clauses = ["basic.scope.class", "class.access.nest"]
mode = "run"
result = 42
*/
template<class T> struct Base {
  int n = 42;
};
class Outer {
  class Inner;

public:
  static int run();
};
class Outer::Inner final : Base<Outer::Inner> {
public:
  int f() { return n; }
};
int Outer::run() { return Inner{}.f(); }
int main() { return Outer::run(); }
