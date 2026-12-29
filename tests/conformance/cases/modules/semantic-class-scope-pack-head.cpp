/* cf-test
purpose = "An expansion of the whole trailing pack preserves the mapping of the first parameter."
clauses = ["module.import", "temp.constr.atomic", "temp.variadic"]
units = ["units/semantic_class_scope_pack_head.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_pack_head;
int main() {
  using R = X<int, char, int>;
  return R{}.f();
}
