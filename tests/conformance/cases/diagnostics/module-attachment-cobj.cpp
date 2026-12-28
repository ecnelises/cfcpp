/* cf-test
purpose = "Diagnose conflicting attachments for a C object and its later definition."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_cobj;
extern "C" int x;
int x = 42; // cf-fail
