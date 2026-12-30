/* cf-test
purpose = "Reject a template head on an ordinary member of an explicitly specialized class."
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
template<> struct O<int> {
  int f();
};
using X = O<int>;
template<> int X::f() { return 42; } // cf-fail
int main() { return 42; }
