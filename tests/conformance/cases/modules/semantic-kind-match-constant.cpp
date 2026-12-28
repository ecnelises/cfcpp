/* cf-test
purpose = "Choose a fixed constant parameter for an imported call forwarding one value."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_constant.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_constant;
struct Target {
  template<class U> int run() { return 5; }
  template<int V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<42>(x);
}
