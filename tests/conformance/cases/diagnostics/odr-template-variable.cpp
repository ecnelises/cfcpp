/* cf-test
purpose = "Corresponding primary variable templates compare the initializer before substitution."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-template-variable.cc"]
*/
template<class T> inline int value = 2; // cf-fail
