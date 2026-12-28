/* cf-test
purpose = "Reject an expanded type argument when only a value pack is present."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_type.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_type;
struct Target {
  template<int... Ns> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
