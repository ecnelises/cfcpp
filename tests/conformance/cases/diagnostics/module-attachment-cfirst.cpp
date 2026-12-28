/* cf-test
purpose = "Do not inherit C linkage across inconsistent module attachments."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_cfirst;
extern "C" int f(int);
int f(int x) { return x; } // cf-fail
