/* cf-test
purpose = "Reading distinct internal non-const objects is an ODR mismatch even for equal initializers."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-nonconst.cc"]
*/
static int n = 21;
inline int read() { return n; } // cf-fail
