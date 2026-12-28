/* cf-test
purpose = "Check access at the point of the requirement before forming a pointer to the result."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "temp.variadic", "expr.prim.req"]
units = ["units/semantic_decltype_bad_private.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_private;
struct Target {
private:
  template<class V> V get();

public:
  template<class... V> int run();
};
int main() {
  Target x;
  return eval<int, short>(x); // cf-fail
}
