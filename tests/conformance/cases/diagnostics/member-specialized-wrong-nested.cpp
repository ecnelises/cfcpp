/* cf-test
purpose = "Reject a nested constructor specialization with no matching signature."
clauses = ["class.qual", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
int g;
template<class T> struct O {
  struct R {
    R(int);
  };
};
using Y = O<int>;
using Z = Y::R;
template<> Z::R() {} // cf-fail
int main() { return 42; }
