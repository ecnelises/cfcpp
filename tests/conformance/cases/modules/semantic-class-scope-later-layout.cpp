/* cf-test
purpose = "A complete-class exception condition uses the final layout of the enclosing type."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_layout.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_layout;
int main() { return noexcept(X<int>{}.f()) ? 42 : 1; }
