/* cf-test
purpose = "Reject a second initializer for an already initialized non-inline constant."
clauses = ["temp.expl.spec", "class.static.data"]
mode = "diagnose"
code = "E.template.specialization"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static const int n = 0;
};
using X = A<int>;
template<> const int X::n = 42; // cf-fail
int main() { return X::n; }
