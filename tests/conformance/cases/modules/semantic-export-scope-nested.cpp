/* cf-test
purpose = "Define a nested class static member inside the exported namespace."
clauses = ["module.interface", "class.static.data"]
units = ["units/semantic_export_scope_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_nested;
int main() { return wire::Packet::Body::n; }
