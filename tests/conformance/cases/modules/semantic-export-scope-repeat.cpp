/* cf-test
purpose = "Define a member in a second exported namespace definition."
clauses = ["module.interface", "class.static.data"]
units = ["units/semantic_export_scope_repeat.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_repeat;
int main() { return wire::Table::count; }
