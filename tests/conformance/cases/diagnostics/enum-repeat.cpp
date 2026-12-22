/* cf-test
purpose = "A second definition is ill-formed even for an empty enumeration."
clauses = ["dcl.enum","basic.def.odr"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
enum class E {};
enum class E {}; // cf-fail
