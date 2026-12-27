/* cf-test
purpose = "The operator takes one string literal before concatenation."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.pragma"
*/
_Pragma("listing" " on") // cf-fail
