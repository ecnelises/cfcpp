/* cf-test
purpose = "An empty expansion cannot supply a required member template parameter."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_missing.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_call_pack_missing;
struct Target {
  template<class U> int run() { return 42; }
};
int main() {
  Target x;
  return eval(x); // cf-fail
}
