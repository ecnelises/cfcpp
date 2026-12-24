/* cf-test
purpose = "Reject undefining the conditional inclusion operator."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef defined // cf-fail
