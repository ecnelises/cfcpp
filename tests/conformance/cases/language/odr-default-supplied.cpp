/* cf-test
purpose = "A supplied argument keeps an unused default out of the inline definition."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/odr-default-supplied.cc"]
*/
int pick(int value = 2);
inline int read() { return pick(21); }
int peer();
int main() { return peer() + read(); }
