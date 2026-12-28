/* cf-test
purpose = "Two valid pointer arguments still cannot match a unary template."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_wrong.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_wrong;
struct Target {
  template<class V> V get();
  template<class> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
