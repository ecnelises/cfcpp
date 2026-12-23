/* cf-test
purpose = "Reject repeated volatile in the member qualifier sequence"
clauses = ["class.mfct","dcl.fct"]
mode = "diagnose"
code = "E.class.cv"
*/
struct S {
  int f() volatile volatile; // cf-fail
};
