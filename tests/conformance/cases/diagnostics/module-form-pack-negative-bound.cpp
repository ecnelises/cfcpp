/* cf-test
purpose = "A negative array bound invalidates the expanded call requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit", "dcl.array"]
units = ["units/semantic_form_pack_negative_bound.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_form_pack_negative_bound;
struct Target {
  template<class... Ts> int run();
};
int main() {
  Target x;
  return eval<-1, 2>(x); // cf-fail
}
