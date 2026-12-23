/* cf-test
purpose = "Reject repeated const in the member qualifier sequence"
clauses = ["class.mfct","dcl.fct"]
mode = "diagnose"
code = "E.class.cv"
*/
struct S {
  int f() const const; // cf-fail
};
