/* cf-test
purpose = "Require access to intermediate nested classes before resolving their members."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class B {
  struct A {
    struct R {
      template<class T> int f(T) { return 42; }
    };
  };
};
class X {
  template<class T> friend int B::A::R::f(T); // cf-fail
};
int main() { return 42; }
