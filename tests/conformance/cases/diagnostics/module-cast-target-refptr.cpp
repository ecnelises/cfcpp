/* cf-test
purpose = "Reject a pointer to a reference when forming a cast target."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_refptr.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_refptr;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<short &, int>(x); // cf-fail
}
