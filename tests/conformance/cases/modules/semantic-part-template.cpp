/* cf-test
purpose = "Instantiate a partition template while compiling the primary interface."
clauses = ["module.unit", "module.import", "temp.inst"]
mode = "run"
result = 42
units = ["units/semantic_part_template_0.cppm","units/semantic_part_template.cppm"]
*/
import semantic_part_template;

int main() { return add(38) + compute() - 40; }
