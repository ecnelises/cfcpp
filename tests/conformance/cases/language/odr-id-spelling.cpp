/* cf-test
purpose = "A common alias for the same type suffices even when the using-declarations spell the type differently."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-id-spelling.cc"]
*/
using Element = int;
template<class T = Element> struct Box;
inline int check() { return sizeof(Box<>*) ? 21 : 0; }
int peer();
int main() { return check() + peer(); }
