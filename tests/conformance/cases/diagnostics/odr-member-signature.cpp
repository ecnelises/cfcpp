/* cf-test
purpose = "A class method parameter alias must name the same type in both definitions."
clauses = ["basic.def.odr", "class.mem"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-member-signature.cc"]
*/
using T = long;
struct X { void set(T); }; // cf-fail
