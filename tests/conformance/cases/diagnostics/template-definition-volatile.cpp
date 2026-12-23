/* cf-test
purpose = "Disallow in-class initialization of a non-inline volatile static member."
clauses = ["class.static.data"]
mode = "diagnose"
code = "E.member.initializer"
*/
struct X {
  static const volatile int n = 42; // cf-fail
};
