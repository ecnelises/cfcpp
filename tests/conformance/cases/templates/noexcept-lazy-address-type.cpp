/* cf-test
purpose = "A deduced function pointer retains a potentially throwing type."
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T t) noexcept(sizeof(t) == 1) { return t; }
int main() {
  auto p = &f<int>;
  static_assert(!noexcept(p(0)));
  return p(42);
}
