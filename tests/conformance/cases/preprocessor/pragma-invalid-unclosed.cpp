/* cf-test
purpose = "A pragma invocation requires a closing parenthesis."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.macro"
*/
_Pragma("setting" // cf-fail
