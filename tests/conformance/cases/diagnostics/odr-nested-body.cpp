/* cf-test
purpose = "Also compare nested defaults reached in an instantiated function body."
clauses = ["basic.def.odr", "temp.param", "temp.inst"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-body.cc"]
*/
template<class T = signed int> struct Inner;
template<class U = Inner<>> struct Outer; // cf-fail
template<class T> int inspect(T) { return sizeof(Outer<>*); }
static int entry() { return inspect(1); }
static int result = entry();
