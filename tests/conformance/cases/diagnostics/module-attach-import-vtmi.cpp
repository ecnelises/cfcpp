/* cf-test
purpose = "Check attachment before replacing an imported variable template definition."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_vtmi.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_vtmi;
template<class U> constexpr U value = U(42); // cf-fail
