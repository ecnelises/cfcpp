/* cf-test
purpose = "An empty expansion contributes no type arguments to a value pack."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_zero.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_zero;
struct Target {
  template<int... N> int run() { return 42; }
};
int main() {
  Target x;
  return eval<>(x);
}
