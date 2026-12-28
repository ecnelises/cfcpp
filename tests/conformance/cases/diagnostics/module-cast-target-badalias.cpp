/* cf-test
purpose = "A cast cannot instantiate an alias that forms a pointer to a reference."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_badalias.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_badalias;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int &, int>(x); // cf-fail
}
