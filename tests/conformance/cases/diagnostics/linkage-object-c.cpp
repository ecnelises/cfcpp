/* cf-test
purpose = "Diagnose conflicting language specifications on a global variable."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.language"
*/
extern int sum;
extern "C" int sum; // cf-fail
