/* cf-test
purpose = "Resolve a static value initialized by a generic lambda capturing the class parameter."
clauses = ["module.import", "temp.constr.atomic", "expr.prim.lambda.capture"]
units = ["units/semantic_class_scope_static_capture.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_static_capture;
int main() { return X<4>{}.f(); }
