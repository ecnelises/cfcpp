/* cf-test
purpose = "Compare used class defaults in a live specialization even when folding erased the template-id from its body."
clauses = ["basic.def.odr", "temp.param", "temp.inst"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-template.cc"]
*/
template<class T, int V = 20+1> struct Box;
template<class T> int size(T) { return sizeof(Box<T>*); } // cf-fail
int force() { return size(1); }
