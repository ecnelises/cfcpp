/* cf-test
purpose = "Reject an inaccessible protected member template."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
protected:
  template<class T> int f(T v) { return v.n; }
};
class X {
  template<class T> friend int A::f(T); // cf-fail
  int n = 42;
};
int main() { return 42; }
