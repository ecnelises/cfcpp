/* cf-test
purpose = "Define a static member within an export block."
clauses = ["module.interface", "class.static.data"]
units = ["units/semantic_export_scope_data.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_data;
int main() { return Data::n; }
