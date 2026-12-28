/* cf-test
purpose = "Reject an invalid conversion to the pointer named by an imported alias."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_nested.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_nested;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
