/* cf-test
purpose = "Complete a class originally forward-declared in the interface partition."
clauses = ["module.unit", "module.import", "basic.types"]
mode = "run"
result = 42
units = ["units/semantic_part_record_0.cppm","units/semantic_part_record.cppm"]
*/
import semantic_part_record;

int main() { return use({40}); }
