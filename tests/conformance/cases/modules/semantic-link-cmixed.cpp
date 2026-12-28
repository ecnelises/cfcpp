/* cf-test
purpose = "Preserve both global-module overloads without exporting their original names."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_cmixed.cppm"]
mode = "run"
result = 42
*/
import semantic_link_cmixed;
int main() { return item(42); }
