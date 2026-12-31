/* cf-test
purpose = "Introduce an exported aggregate type from a partition in the global namespace."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_cls_0.cppm","units/semantic_part_using_cls.cppm"]
*/
import semantic_part_using_cls;

int main() { return X{42}.v; }
