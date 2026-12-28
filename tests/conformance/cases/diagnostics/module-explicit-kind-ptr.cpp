/* cf-test
purpose = "A pack of pointer types cannot satisfy an imported requirement for constants."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_ptr.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_ptr;
struct Target {
  template<int... Ns> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
