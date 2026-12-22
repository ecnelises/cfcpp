/* cf-test
purpose = "Exporting a C language linkage definition makes it available by name"
clauses = ["module.interface","dcl.link"]
mode = "run"
result = 42
units = ["units/foreign.cppm"]
*/
import interop;
int main() { return scale(21); }
