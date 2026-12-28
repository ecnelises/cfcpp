/* cf-test
purpose = "Keep the function argument transformation distinct from the type expansion."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_transform.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_transform;
struct Target {
  template<class... V> int run(V... u) { return (u + ... + 0); }
};
int main() {
  Target x;
  return eval(x, 17, 23);
}
