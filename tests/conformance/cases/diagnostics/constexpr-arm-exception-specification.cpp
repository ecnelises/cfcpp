/* cf-test
purpose = "Check a needed exception specification at a discarded call."
clauses = ["basic.def.odr", "except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T) noexcept(T::bad); // cf-fail
int main() {
  if constexpr (false)
    return f(2);
  return 42;
}
