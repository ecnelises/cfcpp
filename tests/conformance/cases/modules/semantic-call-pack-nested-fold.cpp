/* cf-test
purpose = "The inner expansion consumes the whole type pack for each outer fold element."
clauses = ["module.interface", "temp.variadic", "temp.arg.explicit"]
units = ["units/semantic_call_pack_nested_fold.cppm"]
mode = "run"
result = 42
*/
import semantic_call_pack_nested_fold;
struct Target {
  template<class... U> int run(int n) { return sizeof...(U) + n; }
};
int main() {
  Target x;
  return eval(x, 13, 25);
}
