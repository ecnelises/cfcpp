/* cf-test
purpose = "A size query can apply arithmetic conversions to two earlier parameters."
clauses = ["module.import", "dcl.fct.default", "expr.sizeof"]
units = ["units/semantic_class_binding_prior_pair.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_prior_pair;
int main() { return X<int>{}.f(1, 2); }
