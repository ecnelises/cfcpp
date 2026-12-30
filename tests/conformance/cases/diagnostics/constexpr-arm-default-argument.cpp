/* cf-test
purpose = "Instantiate a default argument used by a discarded call."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T, int x = T::bad) { return 0; } // cf-fail
int main() {
  if constexpr (false)
    return f(2);
  return 42;
}
