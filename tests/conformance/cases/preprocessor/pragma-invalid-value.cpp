/* cf-test
purpose = "Reject a non-string preprocessing token in a pragma operator."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.pragma"
*/
_Pragma(1) // cf-fail
