/* cf-test
purpose = "An empty template-id cannot select an ordinary member in a requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_ordinary.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_call_pack_ordinary;
struct Target {
  int run() { return 42; }
};
int main() {
  Target x;
  return eval(x); // cf-fail
}
