/* cf-test
purpose = "Diagnose duplicate definitions through an alias and the original type."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "diagnose"
code = "E.sema"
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
template<> int X::f() { return 42; }
template<> int O<int>::f() { return 42; } // cf-fail
int main() { return 42; }
