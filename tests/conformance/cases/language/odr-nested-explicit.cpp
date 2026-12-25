/* cf-test
purpose = "Explicitly supplying the inner argument leaves its default unused."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-nested-explicit.cc"]
*/
template<class T = signed int> struct Inner;
template<class U = Inner<int>> struct Outer { int value; };
inline int check() { return Outer<>{21}.value; }
int peer();
int main() { return check() + peer(); }
