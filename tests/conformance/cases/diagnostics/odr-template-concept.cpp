/* cf-test
purpose = "A concept definition cannot use different constraint expressions in two translation units."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-template-concept.cc"]
*/
template<class T> concept C = sizeof(T) > 2; // cf-fail
