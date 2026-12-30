/* cf-test
purpose = "Keep a nested non-static field ineligible for static specialization."
clauses = ["temp.expl.spec", "class.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
int g;
template<class T> struct O {
  struct R {
    int n;
  };
};
using Y = O<int>;
using Z = Y::R;
template<> int Z::n = 42; // cf-fail
int main() { return 42; }
