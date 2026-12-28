/* cf-test
purpose = "Exclude a module-linkage overload declared after the export."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_late.cppm"]
mode = "run"
result = 42
*/
import semantic_link_late;
int main() { return item(42L); }
