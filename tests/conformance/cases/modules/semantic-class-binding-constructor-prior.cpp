/* cf-test
purpose = "A constructor default can inspect a preceding parameter in a size query."
clauses = ["module.import", "dcl.fct.default", "class.ctor"]
units = ["units/semantic_class_binding_constructor_prior.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_constructor_prior;
int main() { return X<int>{1}.v; }
