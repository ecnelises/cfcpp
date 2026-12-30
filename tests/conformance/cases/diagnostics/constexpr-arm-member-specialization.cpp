/* cf-test
purpose = "Check the discarded arm of an explicitly specialized class member."
clauses = ["stmt.if", "temp.expl.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f();
};
template<> int A<int>::f() {
  if constexpr (false)
    return invalid; // cf-fail
  return 42;
}
int main() { return A<int>{}.f(); }
