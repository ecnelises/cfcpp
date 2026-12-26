/* cf-test
purpose = "An explicit C++ redeclaration cannot inherit a previous C language linkage."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.language"
*/
extern "C" void f();
extern "C++" void f(); // cf-fail
