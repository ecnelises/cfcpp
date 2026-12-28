/* cf-test
purpose = "A resolved non-type argument of an imported call cannot match the competing type overload."
clauses = ["module.import", "temp.arg.explicit", "temp.variadic", "temp.deduct"]
units = ["units/semantic_kind_match_single.cppm"]
mode = "run"
result = 42
*/
import semantic_kind_match_single;
struct Target {
  template<class U> int run() { return 5; }
  template<int V> int run() { return V; }
};
int main() {
  Target x;
  return eval<42>(x);
}
