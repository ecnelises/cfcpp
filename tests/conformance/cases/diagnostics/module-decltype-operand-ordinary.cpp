/* cf-test
purpose = "A type computed from a requirement-local parameter cannot supply a value argument."
clauses = ["module.import", "dcl.type.decltype", "temp.arg.explicit", "expr.prim.req"]
units = ["units/semantic_decltype_bad_ordinary.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_decltype_bad_ordinary;
struct Target {
  template<int... Ns> int run();
};
int main() {
  Target x;
  return eval<int>(x); // cf-fail
}
