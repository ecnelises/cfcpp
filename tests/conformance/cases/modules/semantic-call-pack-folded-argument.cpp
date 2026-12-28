/* cf-test
purpose = "Expand the type list independently of a fold in the call argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_folded_argument.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_folded_argument;
struct Target {
  template<class... U> int run(int v) { return (sizeof(U) + ... + v); }
};
int main() {
  Target x;
  return eval(x, 17, 17);
}
