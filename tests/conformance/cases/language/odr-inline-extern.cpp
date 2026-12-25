/* cf-test
purpose = "A declaration with no initializer contributes no second definition of an inline object."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "run"
result = 42
units = ["units/odr-inline-extern.cc"]
*/
inline int n = 20;
int peer();
int main() { int a = peer(); return a + n; }
