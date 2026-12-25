/* cf-test
purpose = "A class template use with all arguments supplied consumes no default, even after an earlier use in a different declaration."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-id-explicit.cc"]
*/
template<class T = int> struct Box;
static Box<>* local;
inline int check() { return sizeof(Box<int>*) ? 21 : 0; }
int peer();
int main() { return check() + peer(); }
