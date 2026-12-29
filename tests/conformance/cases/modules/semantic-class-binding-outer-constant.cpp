/* cf-test
purpose = "Global qualification bypasses a class constant with the same name."
clauses = ["module.import", "dcl.array", "basic.lookup.qual"]
units = ["units/semantic_class_binding_outer_constant.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_outer_constant;
int main() { return sizeof(X<int>) / sizeof(int) + 40; }
