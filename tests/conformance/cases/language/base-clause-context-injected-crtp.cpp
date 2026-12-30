/* cf-test
purpose = "Name the class being defined as an unqualified template argument."
clauses = ["basic.scope.class", "class.pre"]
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
class Outer::Inner final : Base<Inner> {
public:
  int f() { return n; }
};
int Outer::run() { return Inner{}.f(); }
int main() { return Outer::run(); }
