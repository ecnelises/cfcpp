/* cf-test
purpose = "Keep a const reference result bound to the original object."
clauses = ["module.import", "dcl.spec.auto", "dcl.ref"]
mode = "run"
result = 42
units = ["units/semantic_result_qualified.cppm"]
*/
import semantic_result_qualified;

template <class T, class U> constexpr bool same = false;
template <class T> constexpr bool same<T, T> = true;
int main() {
  int x = 40;
  static_assert(same<decltype(as_const_ref(x)), const int &>);
  const auto &r = as_const_ref(x);
  x += 2;
  return &r == &x ? r : 0;
}
