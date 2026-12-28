/* cf-test
purpose = "Reject a reference type argument for the imported constant pack."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_rref.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_rref;
struct Target {
  template<int... Ns> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
