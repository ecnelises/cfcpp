/* cf-test
purpose = "Diagnose class definitions with identical tokens and incompatible packed sizes."
clauses = ["basic.def.odr", "cpp.pragma"]
mode = "diagnose"
code = "E.odr.layout"
units = ["units/odr-layout-size.cc"]
*/
struct Item { char tag; int value; }; // cf-fail
