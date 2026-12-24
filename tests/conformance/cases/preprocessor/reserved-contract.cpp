/* cf-test
purpose = "Protect the contract assertion keyword."
clauses = ["cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define contract_assert(x) // cf-fail
