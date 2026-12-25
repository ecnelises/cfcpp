/* cf-test
purpose = "Equal internal integral constants used by value in class defaults may be different objects."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-id-constant.cc"]
*/
constexpr int size = 21;
template<int N = size> struct Box;
inline int check() { return sizeof(Box<>*) ? size : 0; }
int peer();
int main() { return check() + peer(); }
