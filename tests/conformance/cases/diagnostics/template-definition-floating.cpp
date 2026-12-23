/* cf-test
purpose = "Reject a non-inline floating point static member with an in-class initializer."
clauses = ["class.static.data"]
mode = "diagnose"
code = "E.member.initializer"
*/
struct X {
  static const double n = 42; // cf-fail
};
