/* cf-test
purpose = "Corresponding non-odr-used internal integral constants must have the same value."
clauses = ["basic.def.odr", "basic.link"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-constant-value.cc"]
*/
constexpr int n = 22;
inline int read() { return n; } // cf-fail
