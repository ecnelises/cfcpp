/* cf-test
purpose = "An earlier alias of the current class qualifies a later member in a default argument."
clauses = ["module.import", "dcl.fct.default", "temp.local"]
units = ["units/semantic_class_binding_prior_self.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_prior_self;
int main() { return X<int>{}.f(); }
