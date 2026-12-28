/* cf-test
purpose = "Find the dependent member using the requires-expression local and form a pointer to the result."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_local_ref.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_local_ref;
struct Target {
  template<class V> V get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x);
}
