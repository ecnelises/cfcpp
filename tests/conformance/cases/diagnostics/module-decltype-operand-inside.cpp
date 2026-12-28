/* cf-test
purpose = "The inner expansion must still reject pointers to references."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_inside.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_inside;
struct Target {
  template<class V> V &get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
