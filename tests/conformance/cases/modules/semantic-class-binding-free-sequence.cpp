/* cf-test
purpose = "The second default can refer to the parameter introduced by the preceding default."
clauses = ["module.import", "dcl.fct.default", "basic.scope.param"]
units = ["units/semantic_class_binding_free_sequence.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_free_sequence;
int main() { return f(1); }
