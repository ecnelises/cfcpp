/* cf-test
purpose = "Protect the storage attribute beginning with C++26."
clauses = ["cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef indeterminate // cf-fail
