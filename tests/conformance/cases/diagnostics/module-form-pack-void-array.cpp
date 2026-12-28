/* cf-test
purpose = "Substitution cannot form an array with a void element."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_void_array.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_void_array;
struct Target {
  template<class... Ts> int run();
};
int main() {
  Target x;
  return eval<int, void>(x); // cf-fail
}
