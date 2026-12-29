/* cf-test
purpose = "The parameter pack length is available in the final default argument."
clauses = ["module.import", "dcl.fct.default", "temp.variadic"]
units = ["units/semantic_class_binding_method_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_method_pack;
int main() { return X<int>{}.f<int, int>(1, 2); }
