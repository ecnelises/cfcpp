/* cf-test
purpose = "Substitute a dependent array bound inside an expanded size query."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_type_size.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_type_size;
struct Target {
  template<int... Ns> int run() { return (Ns + ... + 21); }
};
int main() {
  Target x;
  return eval(x, 1, short(), 's');
}
