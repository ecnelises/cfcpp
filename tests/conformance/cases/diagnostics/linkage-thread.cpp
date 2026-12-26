/* cf-test
purpose = "Reject thread_local directly in a language linkage specification."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.storage"
*/
extern "C" thread_local int v; // cf-fail
