/* cf-test
purpose = "Use an explicit integer argument within an exported namespace."
clauses = ["module.interface", "dcl.pre", "temp.explicit"]
units = ["units/semantic_export_scope_out.cppm"]
mode = "run"
result = 42
*/
import semantic_export_scope_out;
int main() { return calc::shift<2>(40); }
