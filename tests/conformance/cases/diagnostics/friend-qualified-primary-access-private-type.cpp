/* cf-test
purpose = "Require access to a class in a friend qualifier."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class B {
  struct A {
    template<class T> int f(T) { return 42; }
  };
};
class X {
  template<class T> friend int B::A::f(T); // cf-fail
};
int main() { return 42; }
