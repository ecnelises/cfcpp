/* cf-test
purpose = "Resolve the owning enum when an unscoped enumerator was named through its enclosing namespace."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_enumx_0.cppm","units/semantic_part_using_enumx.cppm"]
*/
import semantic_part_using_enumx;

int main() { return x; }
