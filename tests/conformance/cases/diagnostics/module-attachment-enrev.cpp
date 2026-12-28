/* cf-test
purpose = "Reject a global definition of an enumeration declared in the named module."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_enrev;
enum class E;
extern "C++" {
enum class E { A }; // cf-fail
}
