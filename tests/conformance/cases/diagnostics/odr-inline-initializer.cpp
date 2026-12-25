/* cf-test
purpose = "Inline variables in different units require the same initializer tokens."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-inline-initializer.cc"]
*/
inline int number = 42; // cf-fail
