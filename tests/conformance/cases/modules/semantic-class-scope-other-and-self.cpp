/* cf-test
purpose = "Look up both the current class and another specialization in one member expression."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_other_and_self.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_other_and_self;
int main() { return X<char>{}.f<int>(); }
