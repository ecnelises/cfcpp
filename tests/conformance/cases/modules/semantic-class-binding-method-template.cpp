/* cf-test
purpose = "A deduced method template argument determines the type of a prior function parameter."
clauses = ["module.import", "dcl.fct.default", "temp.inst"]
units = ["units/semantic_class_binding_method_template.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_method_template;
int main() { return X<int>{}.f(1); }
