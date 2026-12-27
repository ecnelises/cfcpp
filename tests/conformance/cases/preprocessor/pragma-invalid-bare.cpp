/* cf-test
purpose = "The pragma operator requires a parenthesized operand."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.macro"
*/
_Pragma "setting" // cf-fail
