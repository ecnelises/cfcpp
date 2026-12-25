/* cf-test
purpose = "Identical class definition tokens cannot bind a data member's type to different types."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-different-field.cc"]
*/
using Field = long;
struct Item { Field value; }; // cf-fail
