/* cf-test
purpose = "Check access to implicit base construction at an unused defaulted definition."
clauses = ["dcl.fct.def.default", "class.default.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
class Base { Base() = default; };
struct X : Base { X(); };
X::X() = default; // cf-fail
