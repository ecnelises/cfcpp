/* cf-test
purpose = "Forward expanded arithmetic expressions to the imported value overload."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_more.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_more;
struct Target {
  template<class... Us> int run() { return 5; }
  template<int... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<12, 28>(x);
}
