/* cf-test
purpose = "Namespace static inline variables need not have identical definitions."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "run"
result = 42
units = ["units/odr-static-inline.cc"]
*/
static inline int n = 23;
int peer();
int main() { return peer() + n; }
