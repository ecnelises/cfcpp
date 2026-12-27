/* cf-test
purpose = "A user-defined string literal cannot supply the operand of a pragma operator."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.pragma"
*/
_Pragma("listing"_suffix) // cf-fail
