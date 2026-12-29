/* cf-test
purpose = "Continue lookup in an alias of a dependent type after resolving the class qualifier."
clauses = ["module.import", "temp.dep.type"]
units = ["units/semantic_class_scope_dependent_static.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_dependent_static;
int main() { return X<A>{}.f(); }
