/* cf-test
purpose = "Keep namespace scope across the declaration and definition in two module units."
clauses = ["module.import", "dcl.fct.default", "basic.scope.namespace"]
mode = "run"
result = 42
units = ["units/part_defaults_namespace_core.cppm","units/part_defaults_namespace.cppm"]
*/
import part_defaults_namespace;

int main() { return N::f(); }
