/* cf-test
purpose = "An empty array expansion cannot supply a required template argument."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_empty_arity.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_empty_arity;
struct Target {
  template<class> int run();
};
int main() {
  Target x;
  return eval<>(x); // cf-fail
}
