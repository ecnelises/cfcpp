/* cf-test
purpose = "A single type argument in a folded call uses the current outer element."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_outer_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_outer_fold;
struct Target {
  template<class U> int run(int n) { return sizeof(U) + n; }
};
int main() {
  Target x;
  return eval(x, 13, 21);
}
