/* cf-test
purpose = "Promotions apply inside the unevaluated operand of a default argument."
clauses = ["module.import", "dcl.fct.default", "expr.sizeof"]
units = ["units/semantic_class_binding_free_promotion.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_free_promotion;
int main() { return f('a'); }
