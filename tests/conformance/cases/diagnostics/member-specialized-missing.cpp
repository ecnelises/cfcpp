/* cf-test
purpose = "Require a declared class member."
clauses = ["temp.expl.spec", "class.member.lookup"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct O {
  int f() { return 1; }
  static int g() { return 2; }
  struct R {
    int f() { return 3; }
    static int g() { return 4; }
  };
};
using X = O<int>;
template<> int X::z() { return 42; } // cf-fail
int main() { return 42; }
