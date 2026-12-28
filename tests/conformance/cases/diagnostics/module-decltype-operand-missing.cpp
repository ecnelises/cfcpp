/* cf-test
purpose = "Reject a missing member during substitution of the unevaluated type operand."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_missing.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_missing;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
