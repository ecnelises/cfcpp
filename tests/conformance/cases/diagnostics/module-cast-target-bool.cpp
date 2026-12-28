/* cf-test
purpose = "Reject a cast to bool without an available conversion."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_bool.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_bool;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<bool>(x); // cf-fail
}
