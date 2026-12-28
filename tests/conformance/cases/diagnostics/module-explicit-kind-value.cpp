/* cf-test
purpose = "A resolved constant retains its value kind in a requirement for a type pack."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_value.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_value;
struct Target {
  template<class... Us> int run() { return 42; }
};
int main() {
  Target x;
  return eval<13, 29>(x); // cf-fail
}
