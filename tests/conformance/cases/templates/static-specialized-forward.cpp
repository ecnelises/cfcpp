/* cf-test
purpose = "Resolve a later definition to a prior specialization declaration."
clauses = ["temp.expl.spec", "basic.def"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::n;
template<> int X::n = 42;
int main() { return X::n; }
