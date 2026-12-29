/* cf-test
purpose = "Reject an inaccessible private member template."
clauses = ["class.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  template<class T> int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A::f(T); // cf-fail
  int n = 42;
};
int main() { return 42; }
