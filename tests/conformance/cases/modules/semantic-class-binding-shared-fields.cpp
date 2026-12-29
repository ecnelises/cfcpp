/* cf-test
purpose = "A pair of deduced constants gives distinct bounds to fields in a shared declaration."
clauses = ["module.import", "dcl.array", "class.static.data"]
units = ["units/semantic_class_binding_shared_fields.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_shared_fields;
int main() { return sizeof(X<int>) / sizeof(int) + 33; }
