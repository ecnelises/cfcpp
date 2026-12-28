/* cf-test
purpose = "The parenthesized local expression produces a reference that cannot be a pointee."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.ref", "expr.prim.req"]
units = ["units/semantic_decltype_bad_lvalue.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_lvalue;
struct Target {
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
