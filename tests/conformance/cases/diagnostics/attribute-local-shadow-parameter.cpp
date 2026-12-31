/* cf-test
purpose = "A local cannot redeclare the template type parameter."
clauses = ["temp.local", "temp.param"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T T = arg; // cf-fail
  return 42;
}
int main() { return f(42); }
