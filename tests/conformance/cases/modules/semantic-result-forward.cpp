/* cf-test
purpose = "Deduce both collapsed result references from a forwarding cast."
clauses = ["module.import", "dcl.spec.auto", "dcl.ref"]
mode = "run"
result = 42
units = ["units/semantic_result_forward.cppm"]
*/
import semantic_result_forward;

template <class T, class U> constexpr bool same = false;
template <class T> constexpr bool same<T, T> = true;
int main() {
  int x = 40;
  static_assert(same<decltype(relay(x)), int &>);
  static_assert(same<decltype(relay(1)), int &&>);
  relay(x) += 2;
  return x;
}
