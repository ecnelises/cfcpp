/* cf-test
purpose = "Apply an imported template parameter default and type from the enclosing head."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_deep.cppm"]
mode = "run"
result = 42
*/
import semantic_value_deep;
template<int N> struct Holder {
  static constexpr int value = N;
};
static_assert(Value<int, 42, Holder>::value == 42);
int main() { return Value<int, 42, Holder>::value; }
