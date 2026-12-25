/* cf-test
purpose = "Distinct internal const integral objects with the same value can be read without odr-use."
clauses = ["basic.def.odr", "basic.link"]
mode = "run"
result = 42
units = ["units/odr-equal-constant.cc"]
*/
const int n = 3 * 7;
inline int read() { return n; }
int peer();
int main() { return peer() + read(); }
