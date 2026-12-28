/* cf-test
purpose = "Retain the type pack when both constant and type overloads of a dependent member are visible."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_types.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_types;
struct Target {
  template<int... N> int run() { return 5; }
  template<class... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x);
}
