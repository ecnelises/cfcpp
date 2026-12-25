/* cf-test
purpose = "An explicitly defaulted definition cannot leave an uninitialized reference member."
clauses = ["dcl.fct.def.default", "class.default.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct X { int &r; X(); };
X::X() = default; // cf-fail
