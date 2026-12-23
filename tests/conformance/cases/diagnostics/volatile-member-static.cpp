/* cf-test
purpose = "Reject a cv-qualified static member"
clauses = ["class.mfct","class.static.mfct"]
mode = "diagnose"
code = "E.class.cv"
*/
struct S {
  static int f() volatile; // cf-fail
};
