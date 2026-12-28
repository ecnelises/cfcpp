/* cf-test
purpose = "Preserve a cv-qualified pointer pattern when selecting the type pack of an imported call."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_cv.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_cv;
struct Target {
  template<int... Ns> int run() { return 5; }
  template<class... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x);
}
