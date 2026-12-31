/* cf-test
purpose = "Introduce a type under a name already introduced in a namespace inside the partition."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_aliasdup_0.cppm","units/semantic_part_using_aliasdup.cppm"]
*/
import semantic_part_using_aliasdup;

int main() { return X{42}.m; }
