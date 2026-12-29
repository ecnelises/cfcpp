/* cf-test
purpose = "Form a constant pointer to the class through a dependent member alias."
clauses = ["module.import", "temp.local"]
units = ["units/semantic_class_scope_pointer_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pointer_alias;
int main() { return X<int>{}.f(); }
