/* cf-test
purpose = "Do not let a directive hide a language feature macro."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#undef __cpp_concepts // cf-fail
