/* cf-test
purpose = "Reject a reference to void during substitution of the cast target."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_void.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_void;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<void, int>(x); // cf-fail
}
