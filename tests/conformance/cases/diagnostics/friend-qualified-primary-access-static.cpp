/* cf-test
purpose = "Require access to a static member template."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  template<class T> static int f(T v) { return 42; }
};
class X {
  template<class T> friend int A::f(T); // cf-fail
};
int main() { return 42; }
