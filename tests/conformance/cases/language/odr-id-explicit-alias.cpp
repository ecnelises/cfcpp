/* cf-test
purpose = "An explicitly supplied alias argument leaves the other visible defaults unused."
clauses = ["basic.def.odr", "temp.param", "temp.alias"]
mode = "run"
result = 42
units = ["units/odr-id-explicit-alias.cc"]
*/
template<class T = int> using Number = int;
inline Number<int> check() { return 21; }
int peer();
int main() { return check() + peer(); }
