/* cf-test
purpose = "A chained alias of the current template-id preserves static member identity."
clauses = ["module.import", "temp.constr.atomic"]
units = ["units/semantic_class_scope_static_chain.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_static_chain;
int main() {
  using R = X<4, 4>;
  return R{}.f();
}
