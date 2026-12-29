/* cf-test
purpose = "Reject a friend missing volatile on the implicit object."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
struct A {
  template<class T> int f(T v) volatile { return v.n; }
};
class X {
  template<class T> friend int A::f(T); // cf-fail
  int n = 42;
};
int main() { return 42; }
