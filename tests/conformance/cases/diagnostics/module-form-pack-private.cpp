/* cf-test
purpose = "Check access when forming the type of an unevaluated call in a requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.type.decltype"]
units = ["units/semantic_form_pack_private.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_private;
struct Target {
  template<class... U> int run();

private:
  template<class U> U leaf();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
