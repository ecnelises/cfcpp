/* cf-test
purpose = "Reject a variable template definition attached to a different module."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_vtemp;
extern "C++" {
template<class T> extern T v;
}
template<class T> T v = 42; // cf-fail
