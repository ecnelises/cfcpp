/* cf-test
purpose = "Reject undefining the translation date."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __DATE__ // cf-fail
