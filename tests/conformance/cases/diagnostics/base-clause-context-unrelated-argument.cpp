/* cf-test
purpose = "An unrelated class cannot use another class's private nested type as a base argument."
clauses = ["basic.scope.class"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> struct Base {
  int n = 42;
};
class Outer {
  class Inner;

public:
  static int run();
};
struct Other : Base<Outer::Inner> {}; // cf-fail
int main() { return 42; }
