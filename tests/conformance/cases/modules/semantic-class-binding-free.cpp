/* cf-test
purpose = "A free function template queries the size of an earlier parameter."
clauses = ["module.import", "dcl.fct.default", "expr.sizeof"]
units = ["units/semantic_class_binding_free.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_free;
int main() { return f(42); }
