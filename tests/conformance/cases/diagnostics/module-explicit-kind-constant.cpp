/* cf-test
purpose = "A fixed resolved value cannot supply a single type argument."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_constant.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_constant;
struct Target {
  template<class U> int run() { return 42; }
};
int main() {
  Target x;
  return eval<42>(x); // cf-fail
}
