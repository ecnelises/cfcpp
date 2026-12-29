/* cf-test
purpose = "A class alias in the friend qualifier names the original member."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int f(T v) { return v.n; }
};
using E = A;
class X {
  template<class T> friend int E::f(T);
  int n = 42;
};
int main() { return A{}.f(X{}); }
