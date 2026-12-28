/* cf-test
purpose = "Retain requirement locals at an inner expansion site."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_local_inside.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_local_inside;
struct Target {
  template<class V> V get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x);
}
