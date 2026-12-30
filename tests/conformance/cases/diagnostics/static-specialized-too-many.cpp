/* cf-test
purpose = "Reject a second template head on a single enclosing template."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
int g;
template<class T> struct O {
  static int n;
};
using Y = O<int>;
template<> template<> int Y::n = 42; // cf-fail
int main() { return 42; }
