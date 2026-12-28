/* cf-test
purpose = "An unrelated lvalue cannot bind to the required reference type."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_unrelated.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_unrelated;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, long>(x); // cf-fail
}
