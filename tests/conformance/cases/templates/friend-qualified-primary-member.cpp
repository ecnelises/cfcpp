/* cf-test
purpose = "Nominate a member function template from a different class."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct A {
  template<class T> int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A::f(T);
  int n = 42;
};
int main() { return A{}.f(X{}); }
