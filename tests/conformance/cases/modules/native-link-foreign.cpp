/* cf-test
purpose = "Repeat the owner of class and enum parameters in a global function signature."
clauses = ["module.unit", "basic.link", "module.import"]
units = ["units/native_link_foreign.cppm"]
mode = "run"
result = 42
*/
import interop.type;
int main() {
  wire::First v{10};
  return total(v, {21}, wire::Mode::check, v);
}
