/* cf-test
purpose = "A derived qualifier cannot supply a missing primary from its base."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
struct A {
  template<class T> int f(T v) { return v.n; }
};
struct B : A {};
class X {
  int n = 42;
  template<class T> friend int B::f(T); // cf-fail
};
int main() { return 42; }
