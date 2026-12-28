/* cf-test
purpose = "Reject an array type argument for the constant pack in an imported requirement."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_array.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_array;
struct Target {
  template<int... Ns> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
