/* cf-test
purpose = "The out-of-class definition is ill-formed when a member's default constructor is deleted."
clauses = ["dcl.fct.def.default", "class.default.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct Item { Item() = delete; };
struct X { Item item; X(); };
X::X() = default; // cf-fail
