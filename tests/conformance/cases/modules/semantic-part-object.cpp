/* cf-test
purpose = "Define an exported extern object originally declared in the partition."
clauses = ["module.unit", "module.import", "basic.def"]
mode = "run"
result = 42
units = ["units/semantic_part_object_0.cppm","units/semantic_part_object.cppm"]
*/
import semantic_part_object;

int main() { return use() + data - 40; }
