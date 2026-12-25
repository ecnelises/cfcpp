/* cf-test
purpose = "Two template-ids in one default are matched by their own token positions."
clauses = ["basic.def.odr", "temp.param", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-sibling.cc"]
*/
template<class> struct Prior;
Prior<int>* unrelated;
template<class T = signed int> struct Inner;
int read(int n = sizeof(Inner<int>*) + sizeof(Inner<>*)); // cf-fail
inline int check() { return read(); }
