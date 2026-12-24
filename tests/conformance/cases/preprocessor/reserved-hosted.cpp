/* cf-test
purpose = "Keep the hosted implementation indicator constant."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __STDC_HOSTED__ // cf-fail
