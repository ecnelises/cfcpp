/* cf-test
purpose = "An inline reference cannot bind two distinct internal objects of equal value."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-inline-ref.cc"]
*/
static const int number = 21;
inline const int &ref = number; // cf-fail
