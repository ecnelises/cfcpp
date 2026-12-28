/* cf-test
purpose = "Leave unselected calls unevaluated when the local requirement expands to zero arguments."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_local_zerowidth.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_local_zerowidth;
struct Target {
  template<class V> V get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<>(x);
}
