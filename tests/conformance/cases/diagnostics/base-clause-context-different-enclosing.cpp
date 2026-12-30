/* cf-test
purpose = "A nested class definition cannot access another class's private member."
clauses = ["basic.scope.class"]
mode = "diagnose"
code = "E.member.access"
*/
class Other {
  struct B {};
};
class Outer {
  struct Inner;
};
struct Outer::Inner : Other::B {}; // cf-fail
int main() { return 42; }
