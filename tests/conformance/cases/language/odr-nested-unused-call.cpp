/* cf-test
purpose = "A default nesting another call cannot affect a selected overload with an explicit argument."
clauses = ["basic.def.odr", "temp.param", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/odr-nested-unused-call.cc"]
*/
int read(long n) { return int(n); }
template<class T = signed int> struct Inner;
int read(int n = sizeof(Inner<>*));
inline int check() { return read(21L); }
int peer();
int main() { return check() + peer(); }
