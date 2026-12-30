/* cf-test
purpose = "Instantiate a template body if its return type needs deduction."
clauses = ["basic.def.odr", "temp.inst", "dcl.spec.auto"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> auto g(T) {
  static_assert(sizeof(T) == 0); // cf-fail
  return 0;
}
int main() {
  if constexpr (false)
    return g(2);
  return 42;
}
