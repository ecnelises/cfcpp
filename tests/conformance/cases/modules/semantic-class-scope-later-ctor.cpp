/* cf-test
purpose = "An alias can qualify a later class member in a constructor exception specification."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_ctor.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_ctor;
int main() { return noexcept(X<int>{}) && !noexcept(X<char>{}) ? 42 : 1; }
