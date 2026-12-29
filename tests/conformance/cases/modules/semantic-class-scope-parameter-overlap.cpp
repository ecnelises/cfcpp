/* cf-test
purpose = "Read a qualified static member while a parameter of the same name is in scope."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_overlap.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_overlap;
int main() { return noexcept(X<int>{}.f(42)) ? 42 : 1; }
