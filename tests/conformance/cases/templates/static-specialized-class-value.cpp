/* cf-test
purpose = "Apply list initialization to a static object specialization."
clauses = ["temp.expl.spec", "dcl.init.list"]
mode = "run"
result = 42
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static V n;
};
using X = A<int>;
template<> V X::n{42};
int main() { return X::n.i; }
