/* cf-test
purpose = "Check access to an explicitly named member template specialization."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  template<class T> int f(T v) { return 42; }
};
class X {
  friend int A::f<int>(int); // cf-fail
};
int main() { return 42; }
