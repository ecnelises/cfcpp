/* cf-test
purpose = "Preserve volatile in the pointer-to-member function type"
clauses = ["class.mfct","dcl.mptr"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct S {
  int f() volatile { return 1; }
};
int (S::*p)() = &S::f; // cf-fail
