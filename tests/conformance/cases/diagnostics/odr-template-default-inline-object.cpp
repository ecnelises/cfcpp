/* cf-test
purpose = "A default used by an inline variable initializer participates in the object definition."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-template-default-inline-object.cc"]
*/
template<int N = 42> int query();
inline int value = query<>(); // cf-fail
