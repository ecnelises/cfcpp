/* cf-test
purpose = "Ignore the carried type of each resolved value when binding imported explicit arguments."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_direct.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_direct;
struct Target {
  template<class... Us> int run() { return 5; }
  template<int... V> int run() { return (V + ... + 0); }
};
int main() {
  Target x;
  return eval<13, 29>(x);
}
