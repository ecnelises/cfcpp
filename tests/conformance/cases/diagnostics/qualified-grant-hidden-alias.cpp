/* cf-test
purpose = "Check the written private constructor alias before resolving it."
clauses = ["class.access", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  A();
};
class O {
  using Alias = A;
};
class B {
  friend O::Alias::A(); // cf-fail
};
int main() { return 42; }
