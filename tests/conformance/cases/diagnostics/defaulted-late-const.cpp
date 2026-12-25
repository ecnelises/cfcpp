/* cf-test
purpose = "A late default definition that would be deleted for an uninitialized const scalar is invalid."
clauses = ["dcl.fct.def.default", "class.default.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct X { const int n; X(); };
X::X() = default; // cf-fail
