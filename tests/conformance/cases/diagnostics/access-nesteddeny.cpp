/* cf-test
purpose = "A nested class name declared in a private section cannot be used from outside."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  struct Nested {};
};
X::Nested x; // cf-fail
