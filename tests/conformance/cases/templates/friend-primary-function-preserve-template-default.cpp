/* cf-test
purpose = "Preserve an inherited template default through the defining friend."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<class T = int> int f(T);
class X {
  template<class U> friend int f(U) { return n; }
  static constexpr int n = 42;
};
template<class V> int f(V);
int main() { return f(1); }
