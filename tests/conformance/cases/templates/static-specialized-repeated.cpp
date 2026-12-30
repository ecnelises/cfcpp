/* cf-test
purpose = "Allow repeated declarations of the specialization without initializers."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int A<int>::n;
template<> int X::n;
template<> int X::n = 42;
int main() { return X::n; }
