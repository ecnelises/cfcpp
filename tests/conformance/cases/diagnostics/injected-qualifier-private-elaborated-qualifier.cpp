/* cf-test
purpose = "Check intermediate qualifiers in an elaborated type specifier."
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
int main() {
  struct X::P::A a; // cf-fail
  return a.x;
}
