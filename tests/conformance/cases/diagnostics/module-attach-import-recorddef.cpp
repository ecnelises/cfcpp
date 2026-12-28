/* cf-test
purpose = "Reject a forward declaration that would change the attachment of an imported class."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_recorddef.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_recorddef;
struct A; // cf-fail
