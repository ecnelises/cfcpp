/* cf-test
purpose = "Use an export block for a single explicit instantiation definition."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
units = ["units/semantic_export_scope_single.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_single;
int main() { return twice(21); }
