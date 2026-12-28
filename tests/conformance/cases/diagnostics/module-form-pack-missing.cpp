/* cf-test
purpose = "Failure to look up an unevaluated member template invalidates the requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_missing.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_missing;
struct Target {
  template<class... Ts> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
