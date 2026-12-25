/* cf-test
purpose = "Unrelated declarators on either side of an inline variable do not participate in comparison."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "run"
result = 42
units = ["units/odr-inline-separated.cc"]
*/
inline int c = 3, n = 20, d = 4;
int peer();
int main() { int a = peer(); return a + n; }
