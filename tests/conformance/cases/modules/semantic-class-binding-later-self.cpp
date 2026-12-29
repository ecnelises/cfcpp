/* cf-test
purpose = "A later alias of the enclosing class qualifies a dependent static data member."
clauses = ["module.import", "dcl.fct.default", "temp.local"]
units = ["units/semantic_class_binding_later_self.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_later_self;
int main() { return X<int>{}.f(); }
