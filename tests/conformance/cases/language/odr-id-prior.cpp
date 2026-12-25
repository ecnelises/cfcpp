/* cf-test
purpose = "An earlier declaration can provide a dependent default for a class definition with renamed parameters."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-id-prior.cc"]
*/
template<class T, class U = T> struct Box;
template<class V, class W> struct Box { W number; };
inline int check() { return Box<int>{21}.number; }
int peer();
int main() { return check() + peer(); }
