/* cf-test
purpose = "An alias bound refers to the last of a chain of three class constants."
clauses = ["module.import", "dcl.array", "class.static.data"]
units = ["units/semantic_class_binding_intermediate.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_intermediate;
int main() { return X<int>{}.f() + 18; }
