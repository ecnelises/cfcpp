/* cf-test
purpose = "Use a value pack to form the array bounds of explicit template type arguments."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_values.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_values;
struct Target {
  template<class... Ts> int run() { return (sizeof(Ts) + ... + 2); }
};
int main() {
  Target x;
  return eval<2, 3, 5>(x);
}
