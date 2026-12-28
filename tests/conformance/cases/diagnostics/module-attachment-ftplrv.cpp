/* cf-test
purpose = "Reject a function template definition in a different module after a matching declaration."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_ftplrv;
template<class T> int call(T);
extern "C++" {
template<class T> int call(T x) { return x; } // cf-fail
}
