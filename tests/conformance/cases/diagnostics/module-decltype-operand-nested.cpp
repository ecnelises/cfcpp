/* cf-test
purpose = "Reject an invalid pointer type in the argument of a nested class template."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_nested.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_nested;
struct Target {
  template<class V> V &get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
