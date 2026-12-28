/* cf-test
purpose = "Use an out-of-class static member after its definition in an exported namespace."
clauses = ["module.interface", "class.static.data"]
units = ["units/semantic_export_scope_memberref.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_memberref;
int main() { return wire::get(); }
