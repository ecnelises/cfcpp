/* cf-test
purpose = "The injected type is available as a type default of a static member template."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_self.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_default_self;
int main() { return X<int>::f(); }
