/* cf-test
purpose = "A non-const friend does not redeclare a const template."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
struct A {
  template<class T> int f(T v) const { return v.n; }
};
class X {
  template<class T> friend int A::f(T); // cf-fail
  int n = 42;
};
int main() { return 42; }
