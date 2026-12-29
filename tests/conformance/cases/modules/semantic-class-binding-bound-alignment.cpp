/* cf-test
purpose = "The bound and alignment of one declaration use different class constants."
clauses = ["module.import", "class.static.data", "dcl.align", "dcl.array"]
units = ["units/semantic_class_binding_bound_alignment.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_bound_alignment;
int main() { return sizeof(X<int>) + alignof(X<int>) + 18; }
