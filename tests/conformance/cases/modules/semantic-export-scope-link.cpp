/* cf-test
purpose = "Define a static data member in an exported language linkage block."
clauses = ["module.interface", "dcl.link", "class.static.data"]
units = ["units/semantic_export_scope_link.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_link;
int main() { return Base::n; }
