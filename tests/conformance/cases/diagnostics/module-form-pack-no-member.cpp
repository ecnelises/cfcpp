/* cf-test
purpose = "An invalid nested type in a qualified declarator fails substitution."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_no_member.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_no_member;
struct Target {
  template<class... Ts> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
