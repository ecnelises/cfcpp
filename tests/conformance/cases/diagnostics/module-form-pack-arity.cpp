/* cf-test
purpose = "Check the arity of the member template after expanding decltype arguments."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_arity.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_arity;
struct Target {
  template<class U> U leaf();
  template<class U> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
