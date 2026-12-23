/* cf-test
purpose = "Reject conversion from volatile this to an unqualified pointer"
clauses = ["class.mfct","expr.prim.this"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct S {
  int f() volatile {
    S *p = this; // cf-fail
    return 1;
  }
};
