/* cf-test
purpose = "Match a definition written before the granting class."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class X;
template<class T> int f(T x) { return x.n; }
class X {
  template<class T> friend int f(T);
  int n = 42;
};
int main() { return f(X{}); }
