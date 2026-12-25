/* cf-test
purpose = "An abbreviated template definition is compared before substitution."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-template-abbreviated.cc"]
*/
int get(auto n) { return n + 2; } // cf-fail
