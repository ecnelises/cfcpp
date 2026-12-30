/* cf-test
purpose = "Reject a member specialization after a call that instantiated its primary."
clauses = ["temp.expl.spec", "temp.inst"]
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
int r() { return X{}.f(); }
template<> int X::f() { return 42; } // cf-fail
int main() { return r(); }
