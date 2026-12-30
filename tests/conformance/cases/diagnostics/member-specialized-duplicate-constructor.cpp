/* cf-test
purpose = "Reject duplicate constructor specialization definitions."
clauses = ["class.qual", "basic.def.odr"]
mode = "diagnose"
code = "E.sema"
*/
int g;
template<class T> struct O {
  int n;
  O() : n(1) {}
};
using Y = O<int>;
template<> Y::O() : n(42) {}
template<> Y::O() : n(7) {} // cf-fail
int main() { return Y{}.n; }
