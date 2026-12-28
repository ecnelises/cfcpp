/* cf-test
purpose = "A missing call in the target type invalidates the requirement."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_missing.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_missing;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<short>(x); // cf-fail
}
