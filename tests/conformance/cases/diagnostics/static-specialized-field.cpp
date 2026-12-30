/* cf-test
purpose = "Reject a non-static field as a target."
clauses = ["temp.expl.spec", "class.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  int n;
};
using X = A<int>;
template<> int X::n = 42; // cf-fail
int main() { return 42; }
