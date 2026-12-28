/* cf-test
purpose = "Reject a named definition of a globally attached opaque enumeration."
clauses = ["module.unit", "basic.link"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module attachment_en;
extern "C++" {
enum class E;
}
enum class E { A }; // cf-fail
