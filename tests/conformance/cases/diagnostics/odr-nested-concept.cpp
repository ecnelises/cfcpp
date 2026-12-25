/* cf-test
purpose = "A concept-id can consume nested defaults before its result is folded."
clauses = ["basic.def.odr", "temp.param", "temp.constr.atomic"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-concept.cc"]
*/
template<class T = signed int> struct Inner;
template<class T = Inner<>> concept Check = sizeof(T*) > 0; // cf-fail
inline bool valid() { return Check<>; }
