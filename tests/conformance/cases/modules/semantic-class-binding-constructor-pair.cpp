/* cf-test
purpose = "A constructor applies two successive defaults and the latter queries the former parameter."
clauses = ["module.import", "dcl.fct.default", "class.ctor"]
units = ["units/semantic_class_binding_constructor_pair.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_constructor_pair;
int main() { return X<int>{2}.v; }
