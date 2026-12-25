/* cf-test
purpose = "Dependent calls from distinct specializations can use distinct ADL targets."
clauses = ["basic.def.odr", "temp.pre"]
mode = "run"
result = 42
units = ["units/odr-template-distinct.cc"]
*/
namespace b { struct Y {}; int pick(Y) { return 22; } }
template<class T> int get(T n) { return pick(n); }
int peer();
int main() { return peer() + get(b::Y{}); }
