/* cf-test
purpose = "The same external member callee is a valid target in corresponding definitions."
clauses = ["basic.def.odr", "class.mem"]
mode = "run"
result = 42
units = ["units/odr-member-shared.cc"]
*/
int seed();
struct X { int read() { return seed(); } };
int peer();
int main() { return peer() + X{}.read(); }
