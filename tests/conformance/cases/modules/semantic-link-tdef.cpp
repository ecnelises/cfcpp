/* cf-test
purpose = "Keep a typedef for a hidden record usable through an exported using-declaration."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_tdef.cppm"]
mode = "run"
result = 42
*/
import semantic_link_tdef;
int main() { return item{42}.x; }
