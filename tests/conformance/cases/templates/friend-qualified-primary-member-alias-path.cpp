/* cf-test
purpose = "Resolve a nested class alias in a class qualifier."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct L {
  template<class T> int f(T v) { return v.n; }
};
struct O {
  using A = L;
};
class X {
  template<class T> friend int O::A::f(T);
  int n = 42;
};
int main() { return L{}.f(X{}); }
