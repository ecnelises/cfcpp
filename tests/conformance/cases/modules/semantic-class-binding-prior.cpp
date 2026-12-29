/* cf-test
purpose = "The size of an earlier parameter is determined after the class argument is substituted."
clauses = ["module.import", "dcl.fct.default", "expr.sizeof"]
units = ["units/semantic_class_binding_prior.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_prior;
int main() { return X<int>{}.f(3); }
