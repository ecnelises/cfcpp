/* cf-test
purpose = "Reject an opaque redeclaration of an enumeration from a named module."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_enumdef.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_enumdef;
enum class E; // cf-fail
