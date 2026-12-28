/* cf-test
purpose = "A static cast cannot remove pointee constness."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_constdrop.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_constdrop;
struct Target {
  const int *ptr;
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
