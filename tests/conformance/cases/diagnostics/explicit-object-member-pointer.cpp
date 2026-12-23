/* cf-test
purpose = "Reject initialization of a pointer-to-member from an ordinary function pointer"
clauses = ["dcl.fct","dcl.mptr"]
mode = "diagnose"
code = "E.member.conversion"
years = [23,26]
*/
struct S {
  int f(this S &);
};
int (S::*p)() = &S::f; // cf-fail
