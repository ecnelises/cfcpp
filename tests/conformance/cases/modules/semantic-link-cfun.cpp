/* cf-test
purpose = "Keep a C function type available through an exported using-declaration."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cfun.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cfun;
int main() { return sizeof(decltype(item(0))) == sizeof(int) ? 42 : 0; }
