/* cf-test
purpose = "Qualify the pointed-to type separately for each expanded argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_pointer.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_pointer;
struct Target {
  template<class... U> int run() { return (sizeof(U) + ... + 26); }
};
int main() {
  Target x;
  return eval(x, 1, 2);
}
