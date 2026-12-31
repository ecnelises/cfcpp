/* cf-test
purpose = "Resolve a partition function in the associated constraint of an exported template."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_in_constraint_0.cppm","units/semantic_part_using_in_constraint.cppm"]
*/
import semantic_part_using_in_constraint;

int main() { return g(40); }
