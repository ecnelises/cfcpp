/* cf-test
purpose = "A shared enumerator definition cannot evaluate different internal constants."
clauses = ["basic.def.odr", "dcl.enum"]
mode = "diagnose"
code = "E.odr.ifndr.value"
units = ["units/odr-enum-value.cc"]
*/
constexpr int n = 1;
enum class Color { blue = n }; // cf-fail
