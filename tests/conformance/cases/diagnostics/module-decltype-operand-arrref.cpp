/* cf-test
purpose = "Reject an array of references formed in a dependent call requirement."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.array", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_arrref.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_arrref;
struct Target {
  template<class V> V &get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
