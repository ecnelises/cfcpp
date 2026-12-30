/* cf-test
purpose = "Reject an extra template head on an ordinary member."
clauses = ["temp.expl.spec"]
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
template<> template<> int X::f() { return 42; } // cf-fail
int main() { return 42; }
