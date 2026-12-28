/* cf-test
purpose = "Allow a non-exported using-declaration to bind a module-linkage helper."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_ordinary.cppm"]
mode = "run"
result = 42
*/
import semantic_link_ordinary;
int main() { return via(42); }
