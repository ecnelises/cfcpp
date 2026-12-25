/* cf-test
purpose = "An unused ordinary default does not contribute the template-id it contains."
clauses = ["basic.def.odr", "temp.param", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/odr-nested-supplied.cc"]
*/
int read(int n) { return n; }
template<class T = signed int> struct Inner;
int read(int n = sizeof(Inner<>*));
inline int check() { return read(21); }
int peer();
int main() { return check() + peer(); }
