/* cf-test
purpose = "The outer array layer preserves a dependent inner extent."
clauses = ["module.import", "dcl.typedef", "dcl.array"]
units = ["units/semantic_class_binding_two_bounds.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_two_bounds;
int main() { return sizeof(X<int>) / sizeof(int) + 34; }
