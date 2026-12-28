/* cf-test
purpose = "Check a deleted copy constructor even in an unevaluated cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_noncopy.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_noncopy;
struct Target {
  Target() {}
  Target(const Target &) = delete;
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<Target>(x); // cf-fail
}
