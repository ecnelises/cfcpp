/* cf-test
purpose = "Skip the decltype operand for an empty function parameter pack."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_empty.cppm"]
mode = "run"
result = 42
*/
import semantic_form_pack_empty;
struct Target {
  template<class... Ts> int run() { return (sizeof(Ts) + ... + 42); }
};
int main() {
  Target x;
  return eval(x);
}
