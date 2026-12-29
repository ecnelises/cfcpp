/* cf-test
purpose = "A public overload cannot grant access to the selected private member."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  template<class T> int f(T v) { return 0; }

public:
  template<class T> int f(T *v) { return 0; }
};
class X {
  template<class T> friend int A::f(T); // cf-fail
  int n = 42;
};
int main() { return 42; }
