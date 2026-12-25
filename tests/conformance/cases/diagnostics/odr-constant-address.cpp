/* cf-test
purpose = "Taking the address odr-uses the internal constant and rules out the by-value exception."
clauses = ["basic.def.odr", "basic.link"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-constant-address.cc"]
*/
constexpr int n = 21;
inline const int *address() { return &n; } // cf-fail
