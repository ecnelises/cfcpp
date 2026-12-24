/* cf-test
purpose = "Reject defining a predefined name for an unsupported extended type."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define __STDCPP_FLOAT128_T__ 1 // cf-fail
