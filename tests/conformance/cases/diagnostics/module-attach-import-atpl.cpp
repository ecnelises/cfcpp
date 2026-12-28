/* cf-test
purpose = "Check the attachment of an imported alias template."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_atpl.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_atpl;
template<class U> using A = U; // cf-fail
