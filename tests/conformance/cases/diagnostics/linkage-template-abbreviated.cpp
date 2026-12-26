/* cf-test
purpose = "An abbreviated function template cannot have C language linkage."
clauses = ["dcl.link", "temp.pre"]
mode = "diagnose"
code = "E.linkage.template"
*/
extern "C" int read(auto); // cf-fail
