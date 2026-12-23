/* cf-test
purpose = "Reject a cv-qualified namespace function"
clauses = ["class.mfct","dcl.fct"]
mode = "diagnose"
code = "E.class.cv"
*/
int f() volatile; // cf-fail
