/* cf-test
purpose = "Substitute the outer type when matching a concrete template against an imported head."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_head.cppm"]
mode = "run"
result = 42
*/
import semantic_value_head;
template<int N> struct Holder {
  static constexpr int value = N;
};
static_assert(Answer<int, Holder>::value == 42);
int main() { return Answer<int, Holder>::value; }
