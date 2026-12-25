/* cf-test
purpose = "Follow a chain of template defaults through a function parameter even when the outer result is constant."
clauses = ["basic.def.odr", "temp.param", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-chain.cc"]
*/
template<class T = signed int> struct Inner;
template<class U = Inner<>> struct Outer; // cf-fail
template<class V = Outer<>> struct Box;
int read(int n = sizeof(Box<>*));
inline int check() { return read(); }
