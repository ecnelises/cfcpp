/* cf-test
purpose = "Resolve imported pointer arguments against a type pack in the requirement and the call."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_ptr.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_ptr;
struct Target {
  template<int... Ns> int run() { return 5; }
  template<class... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x);
}
