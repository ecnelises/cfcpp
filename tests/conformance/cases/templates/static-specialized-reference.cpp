/* cf-test
purpose = "Preserve the binding of a static reference specialization."
clauses = ["temp.expl.spec", "dcl.init.ref"]
mode = "run"
result = 42
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static int &n;
};
using X = A<int>;
template<> int &X::n = value;
int main() { return X::n; }
