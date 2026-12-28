/* cf-test
purpose = "Check access to the member named in the cast operand."
clauses = ["module.import", "expr.static.cast", "temp.variadic", "expr.prim.req", "dcl.type.decltype"]
units = ["units/semantic_cast_bad_private.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_cast_bad_private;
struct Target {
private:
  int *ptr;

public:
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
