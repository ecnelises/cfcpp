/* cf-test
purpose = "Form each array bound through a member of the local parameter."
clauses = ["module.import", "expr.sizeof", "temp.arg.explicit", "dcl.array", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_local_bound.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_local_bound;
struct Target {
  template<class V> V get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x);
}
