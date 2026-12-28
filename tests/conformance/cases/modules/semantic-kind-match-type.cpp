/* cf-test
purpose = "Check type argument expansion in a requirement before the imported member call."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_type.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_type;
struct Target {
  template<int... Ns> int run() { return 5; }
  template<class... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x);
}
