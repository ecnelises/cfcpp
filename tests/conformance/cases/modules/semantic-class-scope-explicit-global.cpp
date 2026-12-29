/* cf-test
purpose = "Restore conditional explicitness under a leading global qualifier."
clauses = ["module.import", "dcl.fct.spec"]
units = ["units/semantic_class_scope_explicit_global.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_explicit_global;
int main() {
  int s = X<char>{};
  return s + static_cast<int>(X<int>{});
}
