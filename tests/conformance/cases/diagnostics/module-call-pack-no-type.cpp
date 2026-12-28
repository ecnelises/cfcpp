/* cf-test
purpose = "Failure to substitute an expanded member type leaves the requirement unsatisfied."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_no_type.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_call_pack_no_type;
struct Target {
  template<class... T> int run() { return 42; }
};
int main() {
  Target x;
  return eval(x, 1); // cf-fail
}
