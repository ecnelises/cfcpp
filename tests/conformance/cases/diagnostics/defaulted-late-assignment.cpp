/* cf-test
purpose = "A reference member makes an out-of-class defaulted copy assignment definition ill-formed."
clauses = ["dcl.fct.def.default", "class.copy.assign"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct Box { int &item; Box &operator=(const Box &); };
Box &Box::operator=(const Box &) = default; // cf-fail
