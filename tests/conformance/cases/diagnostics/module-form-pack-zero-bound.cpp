/* cf-test
purpose = "A zero array bound in an expanded template argument invalidates the requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_zero_bound.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_zero_bound;
struct Target {
  template<class... Ts> int run();
};
int main() {
  Target x;
  return eval<2, 0, 1>(x); // cf-fail
}
