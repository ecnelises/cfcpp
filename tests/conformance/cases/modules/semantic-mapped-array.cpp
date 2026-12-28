/* cf-test
purpose = "Evaluate a query on an imported array default whose element type and extent were bound earlier."
clauses = ["module.import", "temp.constr.atomic", "temp.constr.order"]
units = ["units/semantic_mapped_array.cppm"]
mode = "run"
result = 42
*/
import semantic_mapped_array;
int main() { return choose(0); }
