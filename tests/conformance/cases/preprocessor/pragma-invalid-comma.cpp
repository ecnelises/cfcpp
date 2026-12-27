/* cf-test
purpose = "The pragma operand cannot contain two comma-separated strings."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.pragma"
*/
_Pragma("first", "second") // cf-fail
