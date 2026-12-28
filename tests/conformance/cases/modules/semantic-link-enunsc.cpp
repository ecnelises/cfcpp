/* cf-test
purpose = "Expose an unscoped enumerator through a namespace using-declaration."
clauses = ["module.interface", "basic.link", "namespace.udecl"]
units = ["units/semantic_link_enunsc.cppm"]
mode = "run"
result = 42
*/
import semantic_link_enunsc;
int main() { return int(item); }
