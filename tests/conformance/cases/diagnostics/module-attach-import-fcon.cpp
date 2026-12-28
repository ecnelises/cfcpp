/* cf-test
purpose = "Match a constrained imported template under parameter renaming."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_fcon.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_fcon;
template<class U> // cf-fail
  requires(sizeof(U) > 1)
int f(U);
