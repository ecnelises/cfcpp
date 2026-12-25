/* cf-test
purpose = "Equal internal constants may initialize inline variables by value."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "run"
result = 42
units = ["units/odr-inline-equal.cc"]
*/
constexpr int n = 21;
inline int value = n;
int peer();
int main() { return peer() + value; }
