/* cf-test
purpose = "Check a private qualifier in a typedef declaration."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  struct P {
    struct A {
      int x = 42;
    };
  };
};
typedef X::P::A T; // cf-fail
int main() { return T{}.x; }
