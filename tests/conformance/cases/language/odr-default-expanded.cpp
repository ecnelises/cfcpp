/* cf-test
purpose = "Different macros can expand into identical default argument tokens."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/odr-default-expanded.cc"]
*/
#define SECOND 21
int pick(int value = SECOND);
inline int read() { return pick(); }
int peer();
int main() { return peer() + read(); }
