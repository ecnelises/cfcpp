/* cf-test
purpose = "A void function result cannot acquire a reference layer."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_voidref.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_voidref;
struct Target {
  template<class V> void get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
