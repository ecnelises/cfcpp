/* cf-test
purpose = "Use the outer type and default even when the nested head contributes an earlier parameter."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_level.cppm"]
mode = "run"
result = 42
*/
import semantic_bound_level;
template<class X, int N> struct K {
  static constexpr int value = N;
};
int main() { return Pick<int, 42, K>::value; }
