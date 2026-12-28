/* cf-test
purpose = "Choose a constant pack for an imported call forwarding explicit values."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_value.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_value;
struct Target {
  template<class... Us> int run() { return 5; }
  template<int... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<13, 29>(x);
}
