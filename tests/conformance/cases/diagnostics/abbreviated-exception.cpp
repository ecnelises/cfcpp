/* cf-test
purpose = "An abbreviated redeclaration must retain a compatible exception specification."
clauses = ["dcl.fct", "temp.over.link", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
int value(auto n) noexcept;
int value(auto x) { return x; } // cf-fail
