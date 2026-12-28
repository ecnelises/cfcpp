/* cf-test
purpose = "A type expansion cannot initialize the member template value parameter."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_kind.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_call_pack_kind;
struct Target {
  template<int V> int run() { return 42; }
};
int main() {
  Target x;
  return eval(x, 1); // cf-fail
}
