/* cf-test
purpose = "An integer literal zero can supply nullptr_t and a null pointer constant can supply an object pointer."
clauses = ["expr.static.cast", "conv.ptr"]
mode = "run"
result = 42
*/
int main() {
  using N = decltype(nullptr);
  auto n = static_cast<N>(0);
  auto p = static_cast<int*>(n);
  return p == nullptr && !static_cast<bool>(n) ? 42 : 0;
}
