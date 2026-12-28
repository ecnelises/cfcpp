/* cf-test
purpose = "Allow an explicit instantiation definition in an export block."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
units = ["units/semantic_export_scope_block.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_block;
int main() { return twice(21); }
