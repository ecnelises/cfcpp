/* cf-test
purpose = "Substitution cannot bind a cv-qualified reference to void."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_void_reference.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_void_reference;
struct Target {
  template<class... Ts> int run();
};
int main() {
  Target x;
  return eval<void, int>(x); // cf-fail
}
