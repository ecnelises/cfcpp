/* cf-test
purpose = "An empty argument list cannot supply a pragma string."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.pragma"
*/
_Pragma() // cf-fail
