/* cf-test
purpose = "Round-trip global-object and function-call default member initializers on ordinary aggregates and aggregate class templates through semantic module interfaces."
clauses = ["module.interface", "class.mem"]
mode = "run"
result = 42
units = ["units/nonconst_member_init.cppm"]
*/
import nonconst_member_init;
int main() {
  RuntimeCfg first{};
  if (first.a != 20 || first.b != 32)
    return 1;
  base_offset = 20;
  RuntimeCfg second{};
  if (second.a != 20 || second.b != 42)
    return 2;
  TmplCfg<10> tc{};
  return tc.v == 32 ? second.b : 3;
}
