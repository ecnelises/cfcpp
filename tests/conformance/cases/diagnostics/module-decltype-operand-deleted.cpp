/* cf-test
purpose = "A deleted member call is invalid even in a dependent decltype operand."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_deleted.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_deleted;
struct Target {
  template<class V> V get() = delete;
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
