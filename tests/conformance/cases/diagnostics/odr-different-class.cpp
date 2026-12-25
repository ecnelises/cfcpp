/* cf-test
purpose = "Diagnose a different definition of the same externally linked class."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-different-class.cc"]
*/
struct Item { long n; }; // cf-fail
