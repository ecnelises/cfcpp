/* cf-test
purpose = "Reject undefining the line counter."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __LINE__ // cf-fail
