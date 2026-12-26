/* cf-test
purpose = "Reject an explicit C redeclaration of a function with C++ language linkage."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.language"
*/
int call(int);
extern "C" int call(int); // cf-fail
