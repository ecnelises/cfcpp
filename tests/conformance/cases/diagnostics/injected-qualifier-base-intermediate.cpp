/* cf-test
purpose = "Check a private qualifier in a base clause."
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
struct Y : X::P::A {}; // cf-fail
int main() { return Y{}.x; }
