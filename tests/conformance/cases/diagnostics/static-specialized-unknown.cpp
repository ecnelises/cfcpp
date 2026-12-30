/* cf-test
purpose = "Require an existing class member."
clauses = ["temp.expl.spec", "class.member.lookup"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::nonexistent = 3; // cf-fail
int main() { return 42; }
