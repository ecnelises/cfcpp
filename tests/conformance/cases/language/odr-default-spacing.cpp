/* cf-test
purpose = "Whitespace and comments in default arguments do not change token identity."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/odr-default-spacing.cc"]
*/
int pick(int value = 20 /* twenty */ + 1);
inline int read() { return pick(); }
int peer();
int main() { return peer() + read(); }
