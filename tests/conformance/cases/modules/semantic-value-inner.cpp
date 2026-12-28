/* cf-test
purpose = "Use the inner type parameter in a nested constant parameter and accept renamed arguments."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_value_inner.cppm"]
mode = "run"
result = 42
*/
import semantic_value_inner;
template<class X, X V> struct Holder {
  static constexpr int value = V;
};
static_assert(Pick<Holder>::value == 42);
int main() { return Pick<Holder>::value; }
