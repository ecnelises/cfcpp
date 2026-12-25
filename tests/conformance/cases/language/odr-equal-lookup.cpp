/* cf-test
purpose = "Different using paths can resolve the corresponding call to the same external function."
clauses = ["basic.def.odr", "basic.scope"]
mode = "run"
result = 42
units = ["units/odr-equal-lookup.cc"]
*/
namespace api { int get(int n); }
using namespace api;
inline int read() { return get(21); }
int peer();
int main() { return peer() + read(); }
