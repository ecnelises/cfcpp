/* cf-test
purpose = "Use a concept from the re-exported partition in a function template."
clauses = ["module.unit", "module.import", "temp.constr"]
mode = "run"
result = 42
units = ["units/semantic_part_constraint_0.cppm","units/semantic_part_constraint.cppm"]
*/
import semantic_part_constraint;

int main() { return use(40); }
