/* cf-test
purpose = "A pointer to a reference cannot be formed from the result of an imported requirement."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_ref.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_ref;
struct Target {
  template<class V> V &get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
