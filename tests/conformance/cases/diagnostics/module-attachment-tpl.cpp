/* cf-test
purpose = "Check the module attachment before merging class template definitions."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_tpl;
extern "C++" {
template<class T> struct A;
}
template<class T> struct A {}; // cf-fail
