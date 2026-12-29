/* cf-test
purpose = "An explicit template-id can determine whether an imported conversion operator is implicit."
clauses = ["module.import", "dcl.fct.spec"]
units = ["units/semantic_class_scope_explicit_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_explicit_conversion;
int main() {
  int s = X<char>{};
  return s + static_cast<int>(X<int>{});
}
