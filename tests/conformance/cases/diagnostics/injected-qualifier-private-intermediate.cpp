/* cf-test
purpose = "Check a private qualifier in a nested type specifier."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  struct T {
    using U = int;
  };
};
int main() {
  A::T::U n = 42; // cf-fail
  return n;
}
