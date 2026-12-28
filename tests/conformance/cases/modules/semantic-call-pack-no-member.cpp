/* cf-test
purpose = "Do not instantiate a missing member type in a zero-length expansion."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_no_member.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_no_member;
struct Target {
  template<class... Ts> int run() { return sizeof...(Ts) + 42; }
};
int main() {
  Target x;
  return eval(x);
}
