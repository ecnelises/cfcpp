/* cf-test
purpose = "Reject cv-qualified pointer arguments substituted into a constant pack."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_cv.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_cv;
struct Target {
  template<int... Ns> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
