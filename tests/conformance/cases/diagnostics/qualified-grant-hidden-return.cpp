/* cf-test
purpose = "Check access to a nested type before a parenthesized function declarator."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class O {
  struct A {
    A();
  };
};
O::A(value)(); // cf-fail
int main() { return 42; }
