/* cf-test
purpose = "Reject a static member function used as a data specialization."
clauses = ["temp.expl.spec", "class.static.mfct"]
mode = "diagnose"
code = "E.template.specialization"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static int n();
};
using X = A<int>;
template<> int X::n = 42; // cf-fail
int main() { return 42; }
