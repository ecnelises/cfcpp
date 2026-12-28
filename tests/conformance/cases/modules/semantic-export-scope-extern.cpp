/* cf-test
purpose = "Allow both an explicit instantiation declaration and its later definition in one export block."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
units = ["units/semantic_export_scope_extern.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_extern;
int main() { return eval(21); }
