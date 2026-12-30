/* cf-test
purpose = "Reject specialization in an unrelated namespace."
clauses = ["temp.expl.spec", "namespace.def"]
mode = "diagnose"
code = "E.template.scope"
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
namespace N {
template<> int X::f() { return 42; } // cf-fail
} // namespace N
int main() { return 42; }
