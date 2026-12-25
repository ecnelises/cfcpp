/* cf-test
purpose = "Typed substitution and token substitution can both fold the same signed default."
clauses = ["basic.def.odr", "temp.param", "temp.alias"]
mode = "run"
result = 42
units = ["units/odr-nested-value-equal.cc"]
*/
template<int I = -1> using Erase = int;
Erase<> earlier;
template<class U = Erase<>> struct Box { U x; };
inline int check() { return Box<>{21}.x; }
int peer();
int main() { return check() + peer(); }
