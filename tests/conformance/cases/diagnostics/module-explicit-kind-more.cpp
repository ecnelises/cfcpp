/* cf-test
purpose = "An expanded arithmetic expression cannot supply an imported type argument."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_more.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_more;
struct Target {
  template<class... Us> int run() { return 42; }
};
int main() {
  Target x;
  return eval<12, 28>(x); // cf-fail
}
