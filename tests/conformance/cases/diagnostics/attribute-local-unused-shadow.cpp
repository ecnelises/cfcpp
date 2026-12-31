/* cf-test
purpose = "Check template parameter hiding before instantiation."
clauses = ["temp.local", "temp.param"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] int T = 42; // cf-fail
  return 42;
}
int main() { return 42; }
