/* cf-test
purpose = "Validate the pragma operand after expanding its macro argument."
clauses = ["cpp.pragma.op"]
mode = "diagnose"
code = "E.cpp.pragma"
*/
#define SETTING "listing" 1
_Pragma(SETTING) // cf-fail
