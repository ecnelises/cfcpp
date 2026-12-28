/* cf-test
purpose = "Reject an enumeration definition corresponding to a named module declaration."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_enum.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_enum;
enum class E { A }; // cf-fail
