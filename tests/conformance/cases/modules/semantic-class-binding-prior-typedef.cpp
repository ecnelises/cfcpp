/* cf-test
purpose = "A class constant sees an earlier typedef with a dependent extent."
clauses = ["module.import", "dcl.typedef", "expr.sizeof"]
units = ["units/semantic_class_binding_prior_typedef.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_prior_typedef;
int main() { return X<int>::k + 26; }
