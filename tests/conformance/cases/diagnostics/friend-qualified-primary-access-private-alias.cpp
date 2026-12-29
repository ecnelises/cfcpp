/* cf-test
purpose = "An inaccessible alias cannot be bypassed by resolving its public target."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  template<class T> int f(T) { return 42; }
};
class B {
  using Alias = A;
};
class X {
  template<class T> friend int B::Alias::f(T); // cf-fail
};
int main() { return 42; }
