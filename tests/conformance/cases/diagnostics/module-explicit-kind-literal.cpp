/* cf-test
purpose = "Reject a literal in an imported requirement expecting type parameters."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_literal.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_kind_literal;
struct Target {
  template<class... Us> int run() { return 42; }
};
int main() {
  Target x;
  return eval<42>(x); // cf-fail
}
