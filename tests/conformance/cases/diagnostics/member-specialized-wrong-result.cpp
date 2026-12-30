/* cf-test
purpose = "Check the result type of a specialization through an alias."
clauses = ["temp.expl.spec", "temp.mem.func"]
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
template<> long X::f() { return 42; } // cf-fail
int main() { return 42; }
