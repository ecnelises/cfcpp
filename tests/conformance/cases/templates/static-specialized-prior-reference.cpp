/* cf-test
purpose = "Bind a reference between the specialization declaration and definition."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> int X::n;
int read() { return X::n; }
template<> int X::n = 42;
int main() { return read(); }
