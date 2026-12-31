/* cf-test
purpose = "An unresolved initializer name cannot be hidden by a leading attribute."
clauses = ["temp.res"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T n = absent; // cf-fail
  return n;
}
int main() { return f(42); }
