/* cf-test
purpose = "Reject an object definition in a linkage specification after a named declaration."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_obj2;
extern int x;
extern "C++" {
int x = 42; // cf-fail
}
