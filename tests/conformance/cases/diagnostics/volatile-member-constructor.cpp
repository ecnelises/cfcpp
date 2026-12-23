/* cf-test
purpose = "Reject a cv-qualified constructor"
clauses = ["class.mfct","class.ctor"]
mode = "diagnose"
code = "E.class.cv"
*/
struct S {
  S() volatile; // cf-fail
};
