/* cf-test
purpose = "The second declarator of an inline variable declaration has its own definition."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-inline-declarator.cc"]
*/
inline int right = 7, shared = 2; // cf-fail
