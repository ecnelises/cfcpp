/* cf-test
purpose = "Check an intermediate qualifier in a friend declaration."
clauses = ["class.access", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class O {
  struct A {
    struct Q {
      ~Q();
    };
  };
};
class B {
  friend O::A::Q::~Q(); // cf-fail
};
int main() { return 42; }
