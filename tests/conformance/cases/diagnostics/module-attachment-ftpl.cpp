/* cf-test
purpose = "Check the module attachment after matching a function template signature."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_ftpl;
extern "C++" {
template<class T> int call(T);
}
template<class T> int call(T x) { return x; } // cf-fail
