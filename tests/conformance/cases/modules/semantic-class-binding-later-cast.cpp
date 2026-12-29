/* cf-test
purpose = "A cast in the default initializer uses the class parameter and a later constant."
clauses = ["module.import", "dcl.fct.default", "class.mem"]
units = ["units/semantic_class_binding_later_cast.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_later_cast;
int main() { return X<int>{}.f(); }
