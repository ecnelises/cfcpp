/* cf-test
purpose = "An exported using-declaration does not acquire a later overload in the target namespace."
clauses = ["module.unit", "module.import", "namespace.udecl"]
mode = "run"
result = 42
units = ["units/semantic_part_using_before_0.cppm","units/semantic_part_using_before.cppm"]
*/
import semantic_part_using_before;

int main() { return f(40.0); }
