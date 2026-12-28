/* cf-test
purpose = "Reject an expanded pointer to reference within a requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_form_pack_pointer_ref.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_pointer_ref;
struct Target {
  template<class... Ts> int run();
};
int main() {
  Target x;
  return eval<int &, long>(x); // cf-fail
}
