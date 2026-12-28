/* cf-test
purpose = "Expand a nested type through a call on the requirement-local variable."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_local_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_local_nested;
struct Target {
  template<class V> V get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x);
}
