/* cf-test
purpose = "Reject an unrelated object converted to a pointer by a dependent cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_ptr.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_ptr;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
