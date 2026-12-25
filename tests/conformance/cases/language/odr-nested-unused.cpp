/* cf-test
purpose = "Explicitly supplying the outer argument keeps the inner template-id out of the shared definition."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-nested-unused.cc"]
*/
template<class T = signed int> struct Inner;
template<class U = Inner<>> struct Outer { int value; };
inline int check() { return Outer<long>{21}.value; }
int peer();
int main() { return check() + peer(); }
