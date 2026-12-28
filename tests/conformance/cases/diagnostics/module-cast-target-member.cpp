/* cf-test
purpose = "Reject a missing member in a dependent cast operand."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_member.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_member;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
