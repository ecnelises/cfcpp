/* cf-test
purpose = "Match array type arguments in the imported constraint and the selected member."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_array.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_array;
struct Target {
  template<int... Ns> int run() { return 5; }
  template<class... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x);
}
