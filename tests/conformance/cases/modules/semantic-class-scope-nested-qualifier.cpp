/* cf-test
purpose = "A nested injected name can qualify an alias depending on the outer parameter."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_nested_qualifier.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_nested_qualifier;
int main() { return X<int>::Y{}.f(); }
