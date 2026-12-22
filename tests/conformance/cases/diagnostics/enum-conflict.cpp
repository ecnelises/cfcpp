/* cf-test
purpose = "Two using-enum declarations cannot introduce distinct enumerators of the same name."
clauses = ["enum.udecl"]
mode = "diagnose"
code = "E.enum.conflict"
*/
enum class A { key };
enum class B { key };
using enum A;
using enum B; // cf-fail
