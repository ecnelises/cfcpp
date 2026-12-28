/* cf-test
purpose = "Instantiate a function template inside an exported namespace."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
units = ["units/semantic_export_scope_ns.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_ns;
int main() { return tools::twice(21); }
