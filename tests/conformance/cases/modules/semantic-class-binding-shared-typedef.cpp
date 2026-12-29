/* cf-test
purpose = "Two typedefs in one declaration use different expressions involving the same class constant."
clauses = ["module.import", "dcl.typedef", "dcl.array"]
units = ["units/semantic_class_binding_shared_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_shared_typedef;
int main() { return sizeof(X<int>) / sizeof(int) + 30; }
