/* cf-test
purpose = "A linkage specification cannot change the attachment of an imported class."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_classlink.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_classlink;
extern "C++" {
struct A; // cf-fail
}
