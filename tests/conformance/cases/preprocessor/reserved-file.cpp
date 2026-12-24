/* cf-test
purpose = "Reject undefining the current source name."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __FILE__ // cf-fail
