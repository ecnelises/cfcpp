/* cf-test
purpose = "Identical omitted arguments on declarations with different parameter names are valid."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "run"
result = 42
units = ["units/odr-default-same.cc"]
*/
int pick(int other = 21);
inline int read() { return pick(); }
int peer();
int main() { return peer() + read(); }
