/* cf-test
purpose = "Static locals belong to the same external inline function across translation units."
clauses = ["basic.def.odr", "basic.scope"]
mode = "run"
result = 42
units = ["units/odr-shared-local.cc"]
*/
inline int read() { static int n = 39; return ++n; }
int peer();
int main() { return peer() == 40 ? read() + 1 : 0; }
