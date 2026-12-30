/* cf-test
purpose = "Check the discarded arm of an explicit function specialization."
clauses = ["stmt.if", "temp.expl.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T);
template<> int f(int) {
  if constexpr (false)
    return invalid; // cf-fail
  return 42;
}
int main() { return f(1); }
