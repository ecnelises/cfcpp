/* cf-test
purpose = "Check access to the selected member template in the imported requirement."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_private.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_call_pack_private;
struct Target {
private:
  template<class... T> int run() { return 42; }
};
int main() {
  Target x;
  return eval(x, 1); // cf-fail
}
