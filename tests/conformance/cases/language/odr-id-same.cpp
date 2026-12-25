/* cf-test
purpose = "Equal template defaults compare successfully across type, expression and object uses."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-id-same.cc"]
*/
template<class T = int> struct Box;
template<class T = Box<>> using Value = int;
inline Box<>* ptr = nullptr;
inline Value<> check() { return sizeof(Box<>*) ? 21 : 0; }
int peer();
int main() { return check() + peer(); }
