/* cf-test
purpose = "Supplying every argument to a variable and concept template leaves the differing type defaults unused."
clauses = ["basic.def.odr", "temp.param"]
mode = "run"
result = 42
units = ["units/odr-id-value-supplied.cc"]
*/
using Element = int;
template<class T = Element> concept Good = true;
template<class T = Element> inline constexpr int number = 21;
inline int check() { return Good<int> ? number<int> : 0; }
int peer();
int main() { return check() + peer(); }
