/* cf-test
purpose = "A static method template preserves parameter positions across successive defaults."
clauses = ["module.import", "dcl.fct.default", "basic.scope.param"]
units = ["units/semantic_class_binding_method_sequence.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_method_sequence;
int main() { return X<int>::f('X'); }
