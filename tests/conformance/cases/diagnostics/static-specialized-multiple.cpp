/* cf-test
purpose = "Require a single declarator for an explicit specialization."
clauses = ["temp.expl.spec", "temp.pre"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::n = 41, X::m = 1; // cf-fail
int main() { return X::n + X::m; }
