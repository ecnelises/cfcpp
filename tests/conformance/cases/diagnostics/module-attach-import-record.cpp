/* cf-test
purpose = "Check the attachment before completing an imported class."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_record.cppm"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
import attach_cross_record;
struct A { // cf-fail
  int v;
};
