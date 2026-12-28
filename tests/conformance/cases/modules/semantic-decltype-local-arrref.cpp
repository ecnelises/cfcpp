/* cf-test
purpose = "Use the declared result of a requirement-local call as an array element."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "dcl.array", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_local_arrref.cppm"]
mode = "run"
result = 42
*/
import semantic_decltype_local_arrref;
struct Target {
  template<class V> V get();
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x);
}
