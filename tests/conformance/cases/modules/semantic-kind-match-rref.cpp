/* cf-test
purpose = "Retain reference arguments when both kinds of imported member overload are visible."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_rref.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_rref;
struct Target {
  template<int... Ns> int run() { return 5; }
  template<class... V> int run() { return 42; }
};
int main() {
  Target x;
  return eval<int, short>(x);
}
