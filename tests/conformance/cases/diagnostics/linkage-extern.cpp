/* cf-test
purpose = "Reject a redundant extern in the single-declaration form."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.storage"
*/
extern "C++" extern int x; // cf-fail
