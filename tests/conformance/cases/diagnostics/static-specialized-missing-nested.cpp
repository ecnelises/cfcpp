/* cf-test
purpose = "Require a declared nested static member."
clauses = ["temp.expl.spec", "temp.mem.class"]
mode = "diagnose"
code = "E.template.specialization"
*/
int g;
template<class T> struct O {
  struct R {
    int x;
  };
};
using Y = O<int>;
using Z = Y::R;
template<> int Z::n = 42; // cf-fail
int main() { return 42; }
