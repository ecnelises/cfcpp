/* cf-test
purpose = "A single default combines a later class constant and a size query on a deduced parameter."
clauses = ["module.import", "dcl.fct.default", "temp.inst"]
units = ["units/semantic_class_binding_method_combined.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_method_combined;
int main() { return X<int>{}.f(1); }
