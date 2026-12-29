/* cf-test
purpose = "Qualification selects a static data member even when a parameter has the same spelling."
clauses = ["module.import", "dcl.fct.default", "basic.lookup.qual"]
units = ["units/semantic_class_binding_qualified_name.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_qualified_name;
int main() { return X<int>{}.f(8); }
