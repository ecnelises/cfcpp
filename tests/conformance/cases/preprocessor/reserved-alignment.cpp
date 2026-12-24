/* cf-test
purpose = "Keep the allocation alignment unchanged."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __STDCPP_DEFAULT_NEW_ALIGNMENT__ // cf-fail
