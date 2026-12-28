/* cf-test
purpose = "An empty expansion cannot supply the required parameter of the local member."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_zerowidth.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_zerowidth;
struct Target {
  template<class V> V get();
  template<class> int run();
};
int main() {
  Target x;
  return eval<>(x); // cf-fail
}
