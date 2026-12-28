/* cf-test
purpose = "Reject sizeof a void expression in an imported array bound."
clauses = ["module.import", "expr.sizeof", "temp.arg.explicit", "dcl.array", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_bound.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_bound;
struct Target {
  template<class V> void get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
