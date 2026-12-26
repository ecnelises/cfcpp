/* cf-test
purpose = "A function template cannot have C language linkage."
clauses = ["dcl.link", "temp.pre"]
mode = "diagnose"
code = "E.linkage.template"
*/
extern "C" template<class T> void print(T); // cf-fail
