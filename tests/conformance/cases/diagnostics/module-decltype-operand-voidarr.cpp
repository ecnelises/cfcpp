/* cf-test
purpose = "Reject an array of void after substituting the declared result type."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_voidarr.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_voidarr;
struct Target {
  template<class V> void get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
