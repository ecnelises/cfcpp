/* cf-test
purpose = "Match a static member template without repeating static."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct A {
  template<class T> static int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A::f(T);
  int n = 42;
};
int main() { return A::f(X{}); }
