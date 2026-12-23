/* cf-test
purpose = "Require an inline specifier to initialize a mutable-type static member in class."
clauses = ["class.static.data"]
mode = "diagnose"
code = "E.member.initializer"
*/
struct X {
  static int n = 42; // cf-fail
};
