/* cf-test
purpose = "Preserve a default argument inherited by a defining friend."
clauses = ["temp.param", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<class T> int f(T, int = 5);
class X {
  template<class U> friend int f(U, int a) { return n + a; }
  static constexpr int n = 37;
};
template<class V> int f(V, int);
int main() { return f(1); }
