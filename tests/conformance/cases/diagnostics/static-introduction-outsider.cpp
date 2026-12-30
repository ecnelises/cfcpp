/* cf-test
purpose = "Reject access from a class with no friendship grant."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class Base {
protected:
  static int f(int n) { return n + 1; }
};
struct Top;
struct Visitor {
  static int run();
};
class Top : private Base {

  using Base::f;
  static int f(void *) { return 1; }
};
int Visitor::run() { return Top::f(41); } // cf-fail
int main() { return Visitor::run(); }
