/* cf-test
purpose = "Forward a literal to the value overload in an imported requirement and call."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_literal.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_literal;
struct Target {
  template<class... Us> int run() { return 5; }
  template<int... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<42>(x);
}
