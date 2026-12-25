/* cf-test
purpose = "A deleted member destructor prevents late defaulting of the containing destructor."
clauses = ["dcl.fct.def.default", "class.dtor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct Part { ~Part() = delete; };
struct X { Part part; ~X(); };
X::~X() = default; // cf-fail
