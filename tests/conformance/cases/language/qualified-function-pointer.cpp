/* cf-test
purpose = "Diagnose an ordinary pointer to a qualified function outside substitution"
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
using Function = void() const &;
using Invalid = Function *; // cf-fail
