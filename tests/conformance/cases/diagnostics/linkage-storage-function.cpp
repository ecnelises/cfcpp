/* cf-test
purpose = "A static function cannot follow a declaration with external linkage."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.storage"
*/
extern "C" int call();
static int call(); // cf-fail
