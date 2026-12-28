/* cf-test
purpose = "Keep a scalar alias usable through an exported using-declaration."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_scalar.cppm"]
mode = "run"
result = 42
*/
import semantic_link_scalar;
int main() { return item(42); }
