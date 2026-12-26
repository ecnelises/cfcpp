/* cf-test
purpose = "A static variable cannot follow a direct declaration with external linkage."
clauses = ["dcl.link", "basic.link"]
mode = "diagnose"
code = "E.linkage.storage"
*/
extern "C" int count;
static int count; // cf-fail
