/* cf-test
purpose = "Resolve a requires-expression local in an unevaluated type operand."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "expr.prim.req"]
units = ["units/semantic_decltype_local_one.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_local_one;
struct Target {
  template<class V> int run();
};
int main() {
  Target x;
  return eval(x);
}
