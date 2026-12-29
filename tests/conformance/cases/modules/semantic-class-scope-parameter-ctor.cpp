/* cf-test
purpose = "A constructor parameter is visible in the constructor exception specification."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_parameter_ctor.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_parameter_ctor;
int main() { return noexcept(X<int>(0)) && !noexcept(X<char>(0)) ? 42 : 1; }
