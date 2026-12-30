/* cf-test
purpose = "Keep a private field accessible to a friend."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
class X {
  friend int main();
  int n = 42;
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
