/* cf-test
purpose = "Reject a repeated alias in a specialized constructor declarator."
clauses = ["class.qual", "temp.expl.spec"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class T> struct O {
  O();
  int n;
};
using B = O<int>;
template<> B::B() : n(42) {} // cf-fail
int main() { return B{}.n; }
