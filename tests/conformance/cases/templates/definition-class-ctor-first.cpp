/* cf-test
purpose = "Check the call in a constructor body following the initializer list."
clauses = ["class.mem", "class.base.init"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int v;
  S(T x) : v(x) { v = missing(v); }
  static int missing(int x) { return x; }
};
int main() { return S<int>{42}.v; }
