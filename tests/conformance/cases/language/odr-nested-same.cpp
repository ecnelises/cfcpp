/* cf-test
purpose = "Equal defaults match even if one translation unit has unrelated template-ids and a different source order."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-nested-same.cc"]
*/
template<class T> struct Other;
Other<char>* first;
template<class T = int> struct Inner;
template<class U = Inner<>> struct Outer { int value; };
inline int check() { return Outer<>{21}.value; }
int peer();
int main() { return check() + peer(); }
