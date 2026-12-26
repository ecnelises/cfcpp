/* cf-test
purpose = "Reject static in a direct language linkage declaration."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.storage"
*/
extern "C" static int v; // cf-fail
