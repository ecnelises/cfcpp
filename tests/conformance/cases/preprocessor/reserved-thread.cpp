/* cf-test
purpose = "Reject undefining the thread support indicator."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __STDCPP_THREADS__ // cf-fail
