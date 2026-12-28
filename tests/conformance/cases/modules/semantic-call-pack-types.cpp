/* cf-test
purpose = "Expand the deduced type pack in an imported explicit member template-id."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_types.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_types;
struct Target {
  template<class... U> int run() { return (sizeof(U) + ... + 36); }
};
int main() {
  Target x;
  return eval(x, int(), short());
}
