/* cf-test
purpose = "Permit translation-unit-local types in unnamed namespaces, static declarations, non-exported aliases, and private fragments"
clauses = ["basic.link", "module.interface"]
mode = "run"
result = 42
units = ["units/expose_ok.cppm"]
*/
import expose_ok;
int main() { return run(); }
