/* cf-test
purpose = "A deleted call is invalid in the operand of the forwarding cast."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_arg.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_arg;
struct Target {
  template<class T> T get() = delete;
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
