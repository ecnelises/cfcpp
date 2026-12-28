/* cf-test
purpose = "Reject a named module definition of a globally attached object."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_obj;
extern "C++" int x;
int x = 42; // cf-fail
