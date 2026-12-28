/* cf-test
purpose = "Substitution fails when the expansion supplies too many explicit type arguments."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_arity.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_call_pack_arity;
struct Target {
  template<class U> int run() { return 42; }
};
int main() {
  Target x;
  return eval(x, 1, 2); // cf-fail
}
