/* cf-test
purpose = "Check constexpr on the later declaration."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> friend constexpr int f(T);
};
template<class T> int f(T) { // cf-fail
  return 42;
}
int main() { return 42; }
