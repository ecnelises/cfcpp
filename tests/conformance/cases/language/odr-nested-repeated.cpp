/* cf-test
purpose = "Both branches of a shared default can name the same nested type."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-nested-repeated.cc"]
*/
template<class T = int> struct Inner;
template<class T = Inner<>> struct Link;
template<class A = Link<>, class B = Link<>> struct Outer { int value; };
inline int check() { return Outer<>{21}.value; }
int peer();
int main() { return check() + peer(); }
