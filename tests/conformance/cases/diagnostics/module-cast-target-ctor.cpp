/* cf-test
purpose = "A cast to the current scalar type needs a valid conversion."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_ctor.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_ctor;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
